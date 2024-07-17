#ifndef CACHE_UNIT_HPP
#define CACHE_UNIT_HPP

#include <string>
#include <systemc.h>
#include "../cache_line/cache_line_dm.hpp"
#include "../storage.hpp"
#include "../../LRUQueue.hpp"
using namespace sc_core;

struct Cache_Unit : public sc_module {
    int cacheline_amount;
    int cacheline_size;
    unsigned memorylatency;
    unsigned cachelatency;
    int offset_bits;
    int index_bits;
    bool isDirectMapped;

    // Modules
    CACHE_LINE_DM **cache_lines;
    STORAGE<32> *storage;

    //LRUQueue (only used for FA cache)
    LRUQueue *lru_queue;

    // Input signals
    sc_in<bool> we_in;
    sc_in<sc_dt::sc_uint<32>> addr_in;
    sc_in<sc_dt::sc_uint<32>> data_in;
    sc_vector<sc_signal<bool>> cache_hits;
    sc_vector<sc_signal<uint32_t>> tags_in;
    sc_vector<sc_signal<sc_dt::sc_uint<32>>> memline_in;

    // Output signals
    sc_out<sc_dt::sc_uint<32>> data_out;
    sc_vector<sc_signal<unsigned int>> read_out;
    sc_signal<unsigned int> addr_out;
    sc_signal<bool> we_out;
    sc_vector<sc_signal<sc_dt::sc_uint<32>>> memline_out;
    sc_vector<sc_vector<sc_signal<sc_dt::sc_uint<32>>>> cache_data_out;

    Cache_Unit(sc_module_name name,int cacheline_size, int cacheline_amount, unsigned memorylatency, unsigned cachelatency,
               int offset_bits, int index_bits, bool isDirectMapped) :
        sc_module(name),cacheline_size(cacheline_size), cacheline_amount(cacheline_amount), memorylatency(memorylatency), cachelatency(cachelatency),
        offset_bits(offset_bits), index_bits(index_bits), cache_hits("cache_hits", cacheline_amount),
        tags_in("tags_in", cacheline_amount), memline_in("memline_in", cacheline_size / 4),
        read_out("read_out", cacheline_amount), memline_out("memline_out", cacheline_size / 4), cache_lines(nullptr),
        storage(nullptr), cache_data_out("cache_data_out", cacheline_amount), isDirectMapped(isDirectMapped) {
        for (int i = 0; i < cacheline_amount; ++i) {
            cache_data_out[i].init(cacheline_size / 4);
        }

        cache_lines = new CACHE_LINE_DM *[cacheline_amount];
        for (int i = 0; i < cacheline_amount; ++i) {
            std::string line_name = "cacheline_" + std::to_string(i);
            cache_lines[i] = new CACHE_LINE_DM(sc_gen_unique_name(line_name.c_str()), cacheline_size);
            cache_lines[i]->tag_in(read_out[i]);
            cache_lines[i]->hit(cache_hits[i]);
            cache_lines[i]->tag_out(tags_in[i]);

            for (int j = 0; j < cacheline_size / 4; ++j) {
                cache_lines[i]->data_out[j](cache_data_out[i][j]);
            }

            std::cout << "Debug: Bound cache line " << i << std::endl;
        }

        storage = new STORAGE<32>("storage", cacheline_size);
        storage->address_in(addr_out);
        storage->we(we_out);
        for (int i = 0; i < storage->result.size(); i++) {
            storage->data[i](memline_out[i]);
            storage->result[i](memline_in[i]);
        }

        //Prefill LRUQueue with all cachelines -> empty = available
        lru_queue = new LRUQueue(cacheline_amount);
        for (int i = 0; i < cacheline_amount; i++) {
            lru_queue->access(i, 0);
        }

        SC_THREAD(process);
        sensitive << we_in << addr_in << data_in;
    }

    ~Cache_Unit() {
        for (int i = 0; i < cacheline_amount; ++i) {
            delete cache_lines[i];
        }
        delete[] cache_lines;
        delete storage;
    }

    uint32_t* read_from_cacheline(int index, int tag){
        std::cout << "reading: " << index << " with tag: "<< std::hex << tag << " from cache" << std::endl;
        if (index < read_out.size()) {
            read_out[index].write(tag);
        } else {
            throw std::runtime_error("index out of bounds");
        }
        wait(SC_ZERO_TIME);

        //Select cacheline at index and retrieve if cache_hit occured
        CACHE_LINE_DM *current_line = cache_lines[index];
        uint32_t* line_vector = new uint32_t[cacheline_size / 4];
        for (int i = 0; i < cacheline_size / 4; i++) {
            line_vector[i] = cache_data_out[index][i].read();
        }
        return line_vector;
    }

    void write_to_cachline(int index, uint32_t* new_line, int tag){
        std::cout << "writing: " << index << " to cache" << std::endl;
        printCacheLineArr(new_line);
        CACHE_LINE_DM *current_line = cache_lines[index];
        current_line->update(tag, new_line);
    }

    void write_to_mem(uint32_t addr, uint32_t* line){
        std::cout << "writing: " << std::hex << addr << " to mem" << std::endl;
        printCacheLineArr(line);
        for (int i = 0; i < cacheline_size / 4; i++) {
            memline_out[i].write(line[i]);
        }
        addr_out.write(addr);
        we_out.write(1);
        wait(SC_ZERO_TIME);
    }

    uint32_t* read_from_mem(uint32_t addr){
        std::cout << "reading: " << std::hex << addr << " from mem" << std::endl;
        addr_out.write(addr);
        we_out.write(0);
        wait(SC_ZERO_TIME);
        uint32_t* line = new uint32_t[cacheline_size / 4];
        for (int i = 0; i < cacheline_size / 4; i++) {
            line[i] = memline_in[i].read();
        }
        return line;
    }

    void process() {
        while (true) {
            //Redundant setup for DM & FA
            wait();
            std::cout << std::endl;
            std::cout << "cache_unit recieved: addr: " << std::hex << addr_in.read() << " we: " << we_in.read() << " data: " << data_in.read() << std::endl;
            int offset = addr_in.read().range(offset_bits - 1, 0);
            int tag = 0;
            int index = 0;
            if(isDirectMapped){
                tag = addr_in.read().range(31, offset_bits + index_bits);
                index = addr_in.read().range(offset_bits + index_bits - 1, offset_bits);
            } else{
                tag = addr_in.read().range(31, offset_bits);
                for (unsigned i = 0; i < read_out.size(); ++i) {
                    read_out[i].write(tag);
                }
                //Indicates index of line with hit -> -1 if no hit occurred
                int hit_index = -1;
                for (unsigned i = 0; i < read_out.size(); ++i) {
                    if (cache_hits[i]) {
                        hit_index = i;
                        break;
                    }
                }
                if(hit_index != -1){
                    index = hit_index;
                } else{
                    index = lru_queue->getIndexToWriteTo();

                }
                //Todo: Implement clocktick instead of placeholder
                lru_queue->access(index, 1337);
            }

            uint32_t* line_vector = read_from_cacheline(index, tag);
            bool cache_hit = cache_hits[index];
            std::cout << "deducted tag: " << std::hex << tag << " hit: " << cache_hit << std::endl;

            if (we_in.read()) {
                std::cout << "writing" << std::endl;
                //WRITE operation
                if(!cache_hit){
                    line_vector = read_from_mem(addr_in.read()); // read line to edit from mem
                }
                line_vector[offset] = data_in.read(); // write change to array
                write_to_cachline(index, line_vector, tag); // write changed array back to cachline
                write_to_mem(addr_in.read(), line_vector); // write cachline back to mem
            } else {
                std::cout << "reading" << std::endl;
                //READ operation
                if(!cache_hit){
                    line_vector = read_from_mem(addr_in.read()); // read line from mem
                    write_to_cachline(index, line_vector, tag); // write line from mem to cache
                }
                data_out.write(line_vector[offset]);
            }
            std::cout << "done" << std::endl;
            std::cout << std::endl;


            // //Implementation specific parts
            // if (isDirectMapped) {
            //     //DIRECT-MAPPED
            //     int tag = addr_in.read().range(31, offset_bits + index_bits);
            //     int index = addr_in.read().range(offset_bits + index_bits - 1, offset_bits);
            //     uint32_t* line_vector = read_from_cacheline(index);
            //     bool cache_hit = cache_hits[index];

            //     if (we_in.read()) {
            //         //WRITE operation
            //         if(!cache_hit){
            //             line_vector = read_from_mem(addr_in.read()); // read line to edit from mem
            //         }
            //         line_vector[offset] = data_in.read(); // write change to array
            //         write_to_cachline(index, line_vector); // write changed array back to cachline
            //         write_to_mem(addr_in.read(), line_vector); // write cachline back to mem
            //     } else {
            //         //READ operation
            //         if(!cache_hit){
            //             line_vector = read_from_mem(addr_in.read()); // read line from mem
            //             write_to_cachline(index, line_vector); // write line from mem to cache
            //         }
            //         data_out.write(line_vector[offset]);
            //     }
            // } else {
            //     // FULLY-ASSOCIATIVE
            //     //Check if tag is already present in Cache
            //     int tag = addr_in.read().range(31, offset_bits);
            //     for (unsigned i = 0; i < read_out.size(); ++i) {
            //         read_out[i].write(tag);
            //     }
            //     //Indicates index of line with hit -> -1 if no hit occurred
            //     int hit_index = -1;
            //     for (unsigned i = 0; i < read_out.size(); ++i) {
            //         if (cache_hits[i]) {
            //             hit_index = i;
            //             break;
            //         }
            //     }

            //     if (we_in.read()) {
            //         //WRITE operation
            //         if (hit_index != -1) {
            //             uint32_t* line_vector = read_from_cacheline(hit_index); // read line to edit from cache
            //             line_vector[offset] = data_in.read(); // write change to array
            //             write_to_cachline(hit_index, line_vector); // write changed array back to cachline
            //             for (int i = 0; i < cacheline_size / 4; i++) {
            //                 memline_out[i].write(line_vector[i]);
            //             }
            //             addr_out.write(addr_in.read());
            //             we_out.write(1);
            //             wait(SC_ZERO_TIME);
            //             //Todo: Implement clocktick instead of placeholder
            //             lru_queue.access(hit_index, 1337);
            //         } else {
            //             addr_out.write(addr_in.read());
            //             we_out.write(0);
            //             wait(SC_ZERO_TIME);
            //             uint32_t new_line[cacheline_size / 4];
            //             for (int i = 0; i < cacheline_size / 4; i++) {
            //                 new_line[i] = memline_in[i].read();
            //             }
            //             new_line[offset] = data_in.read();
            //             for (int i = 0; i < cacheline_size / 4; i++) {
            //                 memline_out[i].write(line_vector[i]);
            //             }
            //             // Update in cache -> search for valid = false -> else use LRU
            //             //Todo: Implement caches_valid vector for valid flag of cache_line
            //             int replacement_index = -1
            //                                     for (unsigned i = 0; i < read_out.size(); ++i) {
            //                 if (!caches_valid[i]) {
            //                     replacement_index = i;
            //                     break;
            //                 }
            //             }
            //             if (replacement_index == -1) {
            //                 replacement_index = lru_queue.getIndexToWriteTo();
            //             }
            //             addr_out.write((old_tag << offset_bits));
            //             we_out.write(1);
            //             wait(SC_ZERO_TIME);
            //             cache_lines[replacement_index]->update(tag, new_line);
            //             //Todo: Implement clocktick instead of placeholder
            //             lru_queue.access(replacement_index, 1337);
            //         }
            //     } else {
            //         //READ operation
            //         if (hit_index != -1) {
            //             data_out.write(cache_data_out[hit_index][offset].read());
            //             //Todo: Implement clocktick instead of placeholder
            //             lru_queue.access(hit_index, 1337);
            //         } else {
            //             //Todo: Same method as DM-Read -> build function
            //             addr_out.write(addr_in.read());
            //             we_out.write(0);
            //             wait(SC_ZERO_TIME);
            //             data_out.write(memline_in[offset].read());
            //             uint32_t write_line[cacheline_size / 4];
            //             for (int i = 0; i < cacheline_size / 4; i++) {
            //                 write_line[i] = memline_in[i].read();
            //             }
            //             // Update in cache -> search for valid = false -> else use LRU
            //             //Todo: Implement caches_valid vector for valid flag of cache_line
            //             int replacement_index = -1
            //                                     for (unsigned i = 0; i < read_out.size(); ++i) {
            //                 if (!caches_valid[i]) {
            //                     replacement_index = i;
            //                     break;
            //                 }
            //             }
            //             if (replacement_index == -1) {
            //                 replacement_index = lru_queue.getIndexToWriteTo();
            //             }
            //             cache_lines[replacement_index]->update(tag, write_line);
            //             //Todo: Implement clocktick instead of placeholder
            //             lru_queue.access(replacement_index, 1337);
            //         }
            //     }
            // }
        }
    }

    void printCacheLineArr(uint32_t* cacheline_arr){
        std::cout << "line:" << std::endl;
        for(int i = 0; i < sizeof(cacheline_arr); i++){
            std::cout << std::hex << cacheline_arr[i] << " ";
        }
        std::cout << std::endl;
    }

    SC_HAS_PROCESS(Cache_Unit);
};

#endif // CACHE_UNIT_HPP
