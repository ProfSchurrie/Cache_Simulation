#ifndef CACHE_UNIT_HPP
#define CACHE_UNIT_HPP

#include <string>
#include <systemc.h>
#include "../cache_line/cache_line_dm.hpp"
#include "../storage.hpp"
#include "../../LRUQueue.hpp"
#include "../cache/cache.hpp"
using namespace sc_core;

struct Cache_Unit : public sc_module {
    int cacheline_amount;
    int cacheline_size;
    unsigned memorylatency;
    unsigned cachelatency;
    int offset_bits;
    int index_bits;
    bool isDirectMapped;
    unsigned int seq;

    // Modules
    CACHE *cache;
    STORAGE<32> *storage;

    //LRUQueue (only used for FA cache)
    LRUQueue *lru_queue;

    // Input signals
    sc_in<bool> we_in;
    sc_in<sc_dt::sc_uint<32>> addr_in;
    sc_in<sc_dt::sc_uint<32>> data_in;
    sc_signal<bool> cache_hits;
    sc_vector<sc_signal<sc_dt::sc_uint<32>>> memline_in;

    sc_vector<sc_signal<sc_dt::sc_uint<32>>> cache_data_out;

    // Output signals
    sc_out<sc_dt::sc_uint<32>> data_out;

    sc_signal<unsigned int> read_out;
    sc_signal<unsigned int> cache_trigger_out;
    sc_signal<bool> ri;
    sc_signal<int> index_in;
    sc_signal<int> index_out;
    sc_signal<unsigned int> addr_out;
    sc_signal<bool> we_out;
    sc_vector<sc_signal<sc_dt::sc_uint<32>>> memline_out;

    Cache_Unit(sc_module_name name, int cacheline_size, int cacheline_amount, unsigned memorylatency, unsigned cachelatency,
               int offset_bits, int index_bits, bool isDirectMapped) :
        sc_module(name), cacheline_size(cacheline_size), cacheline_amount(cacheline_amount), memorylatency(memorylatency), cachelatency(cachelatency),
        offset_bits(offset_bits), index_bits(index_bits), seq(1),
        memline_in("memline_in", cacheline_size / 4),
         memline_out("memline_out", cacheline_size / 4),
        storage(nullptr), cache_data_out("cache_data_out", cacheline_size / 4), isDirectMapped(isDirectMapped) {

        cache = new CACHE("cache", cacheline_size, cacheline_amount);
        cache->tag(read_out);
        cache->index_in(index_out);
        cache->index_out(index_in);
        cache->hit_out(cache_hits);
        cache->trigger_in(cache_trigger_out);
        cache->ri(ri);
        for (int i = 0; i < cacheline_size / 4; ++i) {
            cache->my_data_out[i](cache_data_out[i]);
        }

        ri.write(false);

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
        delete storage;
    }

    uint32_t* read_from_cacheline(int index, int tag) {
        std::cout << "Reading: " << index << " with tag: " << std::hex << tag << " from cache" << std::endl;
        seq++;
        read_out.write(tag);
        index_out.write(index);
        cache_trigger_out.write(seq);
        wait(2,SC_NS);

        // Select cacheline at index and retrieve if cache_hit occurred
        uint32_t* line_vector = new uint32_t[cacheline_size / 4];
        for (int i = 0; i < cacheline_size / 4; i++) {
            line_vector[i] = cache_data_out[i].read();
        }
        return line_vector;
    }

    void write_to_cacheline(int index, uint32_t* new_line, int tag) {
        std::cout << "Writing: " << index << " to cache with tag: " << std::hex << tag << std::endl;
        printCacheLineArr(new_line);
        cache->update(tag, new_line, index);
    }

    void write_to_mem(uint32_t addr, uint32_t* line) {
        std::cout << "Writing: " << std::hex << addr << " to mem" << std::endl;
        printCacheLineArr(line);
        for (int i = 0; i < cacheline_size / 4; i++) {
            memline_out[i].write(line[i]);
        }
        addr_out.write(addr);
        we_out.write(1);
        wait(1,SC_NS);
    }

    uint32_t* read_from_mem(uint32_t addr) {
        std::cout << "Reading: " << std::hex << addr << " from mem" << std::endl;
        addr_out.write(addr);
        we_out.write(0);
        wait(1,SC_NS);
        uint32_t* line = new uint32_t[cacheline_size / 4];
        for (int i = 0; i < cacheline_size / 4; i++) {
            line[i] = memline_in[i].read();
        }
        return line;
    }

void process() {
    while (true) {
        wait();
        // read_out.write(0);
        // for (int i = 0; i < cacheline_size / 4; i++) {
        //     index_out.write(i);
        //     wait(SC_ZERO_TIME);
        // }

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
            read_out.write(tag);
            seq++;
            cache_trigger_out.write(seq);
            ri.write(true);
            wait(2,SC_NS);
            ri.write(false);
            bool hit = cache_hits.read();
            // Indicates index of line with hit -> -1 if no hit occurred
            if (hit) {
                index = index_in.read();
            } else {
                index = lru_queue->getIndexToWriteTo();
            }
            lru_queue->access(index, 1337);  // Todo: Implement clocktick instead of placeholder
        }

        uint32_t* line_vector = read_from_cacheline(index, tag);
        bool cache_hit = cache_hits.read();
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

    SC_HAS_PROCESS(Cache_Unit);
};

#endif // CACHE_UNIT_HPP
