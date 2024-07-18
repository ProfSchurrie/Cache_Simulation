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
    std::vector<sc_signal<uint32_t>> tags_out;
    std::vector<sc_signal<bool>> cache_hits;
    sc_vector<sc_signal<sc_dt::sc_uint<32>>> memline_in;

    sc_vector<sc_vector<sc_signal<sc_dt::sc_uint<32>>>> cache_data_out;

    // Output signals
    sc_out<sc_dt::sc_uint<32>> data_out;
    std::vector<sc_signal<unsigned int>> read_out;
    sc_signal<unsigned int> addr_out;
    sc_signal<bool> we_out;
    sc_vector<sc_signal<sc_dt::sc_uint<32>>> memline_out;

    Cache_Unit(sc_module_name name, int cacheline_size, int cacheline_amount, unsigned memorylatency, unsigned cachelatency,
               int offset_bits, int index_bits, bool isDirectMapped) :
        sc_module(name), cacheline_size(cacheline_size), cacheline_amount(cacheline_amount), memorylatency(memorylatency), cachelatency(cachelatency),
        offset_bits(offset_bits), index_bits(index_bits), cache_hits(cacheline_amount),
        tags_out(cacheline_amount), memline_in("memline_in", cacheline_size / 4),
        read_out(cacheline_amount), memline_out("memline_out", cacheline_size / 4), cache_lines(nullptr),
        storage(nullptr), cache_data_out("cache_data_out", cacheline_amount), isDirectMapped(isDirectMapped) {
        
        for (int i = 0; i < cacheline_amount; ++i) {
            cache_data_out[i].init(cacheline_size / 4);
        }

        cache_lines = new CACHE_LINE_DM *[cacheline_amount];

        for (int i = 0; i < cacheline_amount; ++i) {
            std::string name = "cache_line_" + std::to_string(i);
            cache_lines[i] = new CACHE_LINE_DM(name.c_str(), cacheline_size);

            cache_lines[i]->tag_in(read_out[i]);
            cache_lines[i]->hit(cache_hits[i]);
            for (int j = 0; j < cacheline_size / 4; ++j) {
                cache_lines[i]->data_out[j](cache_data_out[i][j]);
            }
            cache_lines[i]->tag_out(tags_out[i]);

            std::cout << "Debug: Bound cache line " << i << std::endl;
        }

        storage = new STORAGE<32>("storage", cacheline_size);
        storage->address_in(addr_out);
        storage->we(we_out);
        for (int i = 0; i < storage->result.size(); i++) {
            storage->data[i](memline_out[i]);
            storage->result[i](memline_in[i]);
        }

        // Prefill LRUQueue with all cachelines -> empty = available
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

    uint32_t* read_from_cacheline(int index, int tag) {
        std::cout << "Reading: " << index << " with tag: " << std::hex << tag << " from cache" << std::endl;
        if (index < read_out.size()) {
            read_out[index].write(tag);
        } else {
            throw std::runtime_error("Index out of bounds");
        }
        wait(SC_ZERO_TIME);

        // Select cacheline at index and retrieve if cache_hit occurred
        CACHE_LINE_DM *current_line = cache_lines[index];
        uint32_t* line_vector = new uint32_t[cacheline_size / 4];
        for (int i = 0; i < cacheline_size / 4; i++) {
            line_vector[i] = cache_data_out[index][i].read();
        }
        return line_vector;
    }

    void write_to_cacheline(int index, uint32_t* new_line, int tag) {
        std::cout << "Writing: " << index << " to cache with tag: " << std::hex << tag << std::endl;
        printCacheLineArr(new_line);
        CACHE_LINE_DM *current_line = cache_lines[index];
        current_line->update(tag, new_line);
    }

    void write_to_mem(uint32_t addr, uint32_t* line) {
        std::cout << "Writing: " << std::hex << addr << " to mem" << std::endl;
        printCacheLineArr(line);
        for (int i = 0; i < cacheline_size / 4; i++) {
            memline_out[i].write(line[i]);
        }
        addr_out.write(addr);
        we_out.write(1);
        wait(SC_ZERO_TIME);
    }

    uint32_t* read_from_mem(uint32_t addr) {
        std::cout << "Reading: " << std::hex << addr << " from mem" << std::endl;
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
        wait();
        uint32_t test_data[4] = {1, 2, 3, 4};
        cache_lines[0]->update(20, test_data);
        wait(SC_ZERO_TIME);  // Wait for the update to take effect
        read_out[0].write(20);
        wait(SC_ZERO_TIME);  // Ensure the signal is propagated
        Debug_Method();

        bool test_hit = cache_hits[0].read();  // Ensure reading the hit signal
        uint32_t* test_vector = new uint32_t[cacheline_size / 4];
        for (int i = 0; i < cacheline_size / 4; i++) {
            test_vector[i] = cache_data_out[0][i].read();
        }
        std::cout << "Test hit: " << test_hit << std::endl;
        printCacheLineArr(test_vector);

        for (int i = 0; i < cacheline_size / 4; i++) {
            read_out[i].write(0);
        }
        wait(SC_ZERO_TIME);

        std::cout << std::endl;
        std::cout << "Cache unit received: addr: " << std::hex << addr_in.read() << " we: " << we_in.read() << " data: " << data_in.read() << std::endl;
        int offset = addr_in.read().range(offset_bits - 1, 0);
        int tag = 0;
        int index = 0;
        if (isDirectMapped) {
            tag = addr_in.read().range(31, offset_bits + index_bits);
            index = addr_in.read().range(offset_bits + index_bits - 1, offset_bits);
        } else {
            tag = addr_in.read().range(31, offset_bits);
            for (unsigned i = 0; i < read_out.size(); ++i) {
                read_out[i].write(tag);
            }
            // Indicates index of line with hit -> -1 if no hit occurred
            int hit_index = -1;
            for (unsigned i = 0; i < read_out.size(); ++i) {
                if (cache_hits[i].read()) {  // Ensure reading the hit signal
                    hit_index = i;
                    break;
                }
            }
            if (hit_index != -1) {
                index = hit_index;
            } else {
                index = lru_queue->getIndexToWriteTo();
            }
            lru_queue->access(index, 1337);  // Todo: Implement clocktick instead of placeholder
        }

        uint32_t* line_vector = read_from_cacheline(index, tag);
        bool cache_hit = cache_hits[index].read();
        std::cout << "Deducted tag: " << std::hex << tag << " hit: " << cache_hit << std::endl;

        if (we_in.read()) {
            std::cout << "Writing" << std::endl;
            // WRITE operation
            if (!cache_hit) {
                line_vector = read_from_mem(addr_in.read());  // read line to edit from mem
            }
            line_vector[offset] = data_in.read();  // write change to array
            write_to_cacheline(index, line_vector, tag);  // write changed array back to cacheline
            write_to_mem(addr_in.read(), line_vector);  // write cacheline back to mem
        } else {
            std::cout << "Reading" << std::endl;
            // READ operation
            if (!cache_hit) {
                line_vector = read_from_mem(addr_in.read());  // read line from mem
                write_to_cacheline(index, line_vector, tag);  // write line from mem to cache
            }
            data_out.write(line_vector[offset]);
        }
        std::cout << "Done" << std::endl;
        std::cout << std::endl;
    }
}

    void printCacheLineArr(uint32_t* cacheline_arr) {
        std::cout << "Line:" << std::endl;
        for (int i = 0; i < cacheline_size / 4; i++) {
            std::cout << std::hex << cacheline_arr[i] << " ";
        }
        std::cout << std::endl;
    }

    void Debug_Method() {
        bool ch0 = cache_hits[0].read();
        bool ch1 = cache_hits[1].read();
        bool ch2 = cache_hits[2].read();
        bool ch3 = cache_hits[3].read();
        bool ch4 = cache_hits[4].read();
        bool ch5 = cache_hits[5].read();
        bool ch6 = cache_hits[6].read();
        bool ch7 = cache_hits[7].read();

        unsigned int cdi00 = cache_data_out[0][0].read();
        unsigned int cdi01 = cache_data_out[0][1].read();
        unsigned int cdi02 = cache_data_out[0][2].read();
        unsigned int cdi03 = cache_data_out[0][3].read();

        unsigned int cdi10 = cache_data_out[1][0].read();
        unsigned int cdi11 = cache_data_out[1][1].read();
        unsigned int cdi12 = cache_data_out[1][2].read();
        unsigned int cdi13 = cache_data_out[1][3].read();

        unsigned int cdi20 = cache_data_out[2][0].read();
        unsigned int cdi21 = cache_data_out[2][1].read();
        unsigned int cdi22 = cache_data_out[2][2].read();
        unsigned int cdi23 = cache_data_out[2][3].read();

        unsigned int cdi30 = cache_data_out[3][0].read();
        unsigned int cdi31 = cache_data_out[3][1].read();
        unsigned int cdi32 = cache_data_out[3][2].read();
        unsigned int cdi33 = cache_data_out[3][3].read();

        unsigned int cdi40 = cache_data_out[4][0].read();
        unsigned int cdi41 = cache_data_out[4][1].read();
        unsigned int cdi42 = cache_data_out[4][2].read();
        unsigned int cdi43 = cache_data_out[4][3].read();

        unsigned int cdi50 = cache_data_out[5][0].read();
        unsigned int cdi51 = cache_data_out[5][1].read();
        unsigned int cdi52 = cache_data_out[5][2].read();
        unsigned int cdi53 = cache_data_out[5][3].read();
        
        unsigned int cdi60 = cache_data_out[6][0].read();
        unsigned int cdi61 = cache_data_out[6][1].read();
        unsigned int cdi62 = cache_data_out[6][2].read();
        unsigned int cdi63 = cache_data_out[6][3].read();

        unsigned int cdi70 = cache_data_out[7][0].read();
        unsigned int cdi71 = cache_data_out[7][1].read();
        unsigned int cdi72 = cache_data_out[7][2].read();
        unsigned int cdi73 = cache_data_out[7][3].read();

        bool test = cache_lines[2]->hit.read();
        return;
    }

    SC_HAS_PROCESS(Cache_Unit);
};

#endif // CACHE_UNIT_HPP
