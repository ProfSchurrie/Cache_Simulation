#ifndef CACHE_UNIT_HPP
#define CACHE_UNIT_HPP

#include <systemc.h>
#include "../memory.hpp"
#include "../../LRUQueue.hpp"
#include "../cache/cache.hpp"
using namespace sc_core;

/**
 * Cache unit module implementation: Cache manager & core logic
 *
 * Variables:
 * cacheline_amount: int - Number of cache lines in cache
 * cacheline_size: int - Size of cache line in byte
 * cachelatency: unsigned - Latency of fetching data from cache in cycles
 * memorylatency: unsigned - Latency of fetching data from memory in cycles
 * offset_bits: int - Number of offset bits in address
 * index_bits: int - Number of index bits in address -> only relevant for direct-mapped-caching
 * isDirectMapped: bool - Indicates if the cache should have the behavior of a direct-mapped or fully-associative cache
 * seq: unsigned int - Current sequence number
 * lru_queue: LRUQueue* - Implementation of a LRUQueue for the fully-associative cache replacement algorithm
 *
 * Modules:
 * cache: CACHE* - Cache module as helper for cache line operations
 * memory: Memory* - Memory module as an abstraction of a real-world memory implementation
 *
 * Signals in:
 * we_in: bool - Write-enabled-flag to indicate read/write operation by the CPU unit
 * addr_in: sc_uint<32> - Address of operation by the CPU unit
 * data_in: sc_uint<32> - Data block to by written to the cache by the CPU unit
 * cache_hits: bool - Indicates if a hit occured for current request to the Cache module
 * memline_in: vector of sc_uint<32> - Data for whole cache line for current request to the Memory module
 * cache_data_out: vector of sc_uint<32> - Data of whole cache line for current request to the Cache module
 * index_in: int - Resolved index from request to Cache module
 *
 * Signals out:
 * data_out: sc_uint<32> - Forwarding of requested data block to the CPU unit
 * read_out: unsigned int - Forwarding the tag of the requested data to the Cache module
 * cache_trigger_out: unsigned int - Forwarding of the secondary trigger signal to the Cache module
 * ri: bool - Indicating to the cache module if the index of a request has to be resolved
 * index_out: int - Index for request to the Cache module
 * addr_out: unsigned int - Address for request to the Memory module
 * we_out: bool - Write-enabled-flag for read/write operation to the Memory module
 * memline_out: vector of sc_uint<32> - Data of cache line to be written ot memory
 */
struct Cache_Unit : public sc_module {
    int cacheline_amount;
    int cacheline_size;
    unsigned cachelatency;
    unsigned memorylatency;
    int offset_bits;
    int index_bits;
    bool isDirectMapped;
    unsigned int seq;
    /// LRUQueue (only used for FA cache)
    LRUQueue *lru_queue;

    /// Modules
    CACHE *cache;
    MEMORY<32> *memory;

    /// Input
    sc_in<bool> we_in;
    sc_in<sc_dt::sc_uint<32>> addr_in;
    sc_in<sc_dt::sc_uint<32>> data_in;
    sc_signal<bool> cache_hits;
    sc_vector<sc_signal<sc_dt::sc_uint<32>>> memline_in;
    sc_vector<sc_signal<sc_dt::sc_uint<32>>> cache_data_out;
    sc_signal<int> index_in;


    /// Output
    sc_out<sc_dt::sc_uint<32>> data_out;
    sc_out<bool> hit_out;

    sc_signal<unsigned int> read_out;
    sc_signal<unsigned int> cache_trigger_out;
    sc_signal<bool> ri;
    sc_signal<int> index_out;
    sc_signal<unsigned int> addr_out;
    sc_signal<bool> we_out;
    sc_vector<sc_signal<sc_dt::sc_uint<32>>> memline_out;

    /**
     * Cache unit constructor
     * @param name: sc_module_name - Name of module instance
     * @param cacheline_size: int - Size of cache line in byte
     * @param cacheline_amount: int - Number of cache lines
     * @param memorylatency: unsigned - Memory latency in cycles
     * @param cachelatency: unsigned - Cache latency in cycles
     * @param offset_bits: int - Number of offset bits
     * @param index_bits: int - Number of index bits, only relevant for direct-mapped cache
     * @param isDirectMapped: bool - True is a direct-mapped cache, false a fully-associative cache
     * Initializes Cache and Memory module and prefills a LRUQueue with all cache lines
     * Assignment of process() as SC_METHOD
     * Sensitivity for we_in, addr_in, data_in signals
     */
    Cache_Unit(sc_module_name name, int cacheline_size, int cacheline_amount, unsigned memorylatency, unsigned cachelatency,
               int offset_bits, int index_bits, bool isDirectMapped) :
        sc_module(name), cacheline_size(cacheline_size), cacheline_amount(cacheline_amount), memorylatency(memorylatency), cachelatency(cachelatency),
        offset_bits(offset_bits), index_bits(index_bits), seq(1),
        memline_in("memline_in", cacheline_size / 4),
         memline_out("memline_out", cacheline_size / 4),
        memory(nullptr), cache_data_out("cache_data_out", cacheline_size / 4), isDirectMapped(isDirectMapped) {

        /// Initialize Cache module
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

        /// Initialize Memory module
        memory = new MEMORY<32>("memory", cacheline_size);
        memory->address_in(addr_out);
        memory->we(we_out);
        for (int i = 0; i < memory->result.size(); i++) {
            memory->data[i](memline_out[i]);
            memory->result[i](memline_in[i]);
        }

        /// Prefill LRUQueue with all cachelines -> empty = available
        lru_queue = new LRUQueue(cacheline_amount);
        for (int i = 0; i < cacheline_amount; i++) {
            lru_queue->access(i, 0);
        }

        SC_THREAD(process);
        sensitive << we_in << addr_in << data_in;
    }

    /// Cache unit destructor
    ~Cache_Unit() {
        delete memory;
        delete cache;
        delete lru_queue;
    }


    /**
     * Method for a read operation from a cache line by index and tag
     * @param index: int - Index in cache of cache line to read
     * @param tag: int - Tag of cache line to read
     * @return line_vector: uint32_t* - Data of the cache line
     */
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

    /**
     * Method for a write operation to a cache line by its index
     * @param index: int - Index to write data to
     * @param new_line: uint32 - Data to be written on the cache line
     * @param tag: int - Tag of the operation data, has to be written to the cache
     */
    void write_to_cacheline(int index, uint32_t* new_line, int tag) {
        std::cout << "Writing: " << index << " to cache with tag: " << std::hex << tag << std::endl;
        printCacheLineArr(new_line);
        cache->update(tag, new_line, index);
    }

    /**
     * Method for a write operation to memory by address
     * @param addr: uint32_t - Address of data to be written to memory
     * @param line: uint32_t* - Data to be written to memory
     */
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

    /**
     * Method for a read operation from memory by address
     * @param: addr: uint32_t - Address of data to read
     * @return line: uint32_t* - Data for cache line read from memory
     */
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

    /**
     * SystemC process method
     * Determines the index relevant for the operation by cache type.
     * Uses helper methods to read & write to cache and implements a write-through and read-through policy
     * when accessing the memory with helper methods
     */
    void process() {
        while (true) {
            wait();
            // read_out.write(0);
            // for (int i = 0; i < cacheline_size / 4; i++) {
            //     index_out.write(i);
            //     wait(SC_ZERO_TIME);
            // }

            /// Determine index by cache type -> index bits for direct-mapped, iteration of cache line tags for fully-associative
            std::cout << std::endl;
            std::cout << "Cache unit received: addr: " << std::hex << addr_in.read() << " we: " << we_in.read() << " data: " << data_in.read() << std::endl;

            int offset;
            if (offset_bits <= 0) {
                offset = 0;
            } else {
                offset = addr_in.read().range(offset_bits - 1, 0);
            }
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
                /// Write
                std::cout << "Writing" << std::endl;
                /// WRITE operation
                if (!cache_hit) {
                    delete[] line_vector;
                    line_vector = read_from_mem(addr_in.read());  // read line to edit from mem
                }
                line_vector[offset] = data_in.read();  // write change to array
                write_to_cacheline(index, line_vector, tag);  // write changed array back to cacheline
                /// Write-through
                write_to_mem(addr_in.read(), line_vector);  // write cacheline back to mem
            } else {
                /// Read
                std::cout << "Reading" << std::endl;
                // READ operation
                if (!cache_hit) {
                    delete[] line_vector;
                    line_vector = read_from_mem(addr_in.read());  // read line from mem
                    /// Read-through
                    write_to_cacheline(index, line_vector, tag);  // write line from mem to cache
                }
                data_out.write(line_vector[offset]);
            }

            hit_out.write(cache_hit);

            delete[] line_vector;

            std::cout << "Done" << std::endl;
            std::cout << std::endl;
        }
    }

    /**
     * Method for displaying a cache line in string representation in a human-readable format
     * @param: cachline_arr: uint32_t* - Data of cache line to be printed
     */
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
