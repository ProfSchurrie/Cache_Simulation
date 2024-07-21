#ifndef CPU_UNIT_HPP
#define CPU_UNIT_HPP

#include <systemc.h>
#include "../project.hpp"
#include "./cache_unit/cache_unit.hpp"

/**
 * CPU unit implementation: Module representing the CPU communicating its requests to the cache unit
 *
 * Variables:
 * cycles: int - Number of simulated cycles
 * isDirectMapped: bool - Indicates if cache is direct-mapped or fully-associative
 * cacheLines: int - Number of cache lines
 * cacheLineSize: int - Size of cache line in byte
 * cacheLatency: int - Latency of fetching data from cache in cycles
 * memoryLatency: int - Latency of fetching data from memory in cycles
 * numRequests: size_t - Number of requests for the simulation
 * requests: Request* - Request objects for the simulation
 * cache_unit: Cache_Unit* - Cache unit module as cache manager & core logic
 * elapsed_cycles: int - Number of cycles already used so far
 * hits: int - Number of cache hits
 * misses: int - Number of cache misses
 * earlyFinished: bool - Indicates if the simulation was aborted because elapsed_cycles > cycles
 *
 * Signals in:
 * clk: bool - Main system clock
 * data_in: sc_uint<32> - Result data for the request
 *
 * Signals out:
 * address: sc_uint<32> - Address of read/write request to the cache
 * data_out: sc_uint<32> - Data block to be written to the cache
 * we: bool - Write-enabled-flag for read/write operation to the cache
 */
SC_MODULE(CPU_UNIT) {
    int cycles;
    bool isDirectMapped;
    int cacheLines;
    int cacheLatency;
    int memoryLatency;
    int cacheLineSize;
    size_t numRequests;
    Request *requests;
    Cache_Unit *cache_unit;
    int elapsed_cycles;
    int hits;
    int misses;
    bool earlyFinished;

    sc_in<bool> clk;

    sc_signal<sc_dt::sc_uint<32>> address, data_in, data_out;
    sc_signal<bool> we, hit;

    SC_CTOR(CPU_UNIT);

    /**
     * CPU unit constructor
     * @param name: sc_module_name - Name of module instance
     * @param cycles: int - Number of simulated cycles
     * @param isDirectMapped: bool - Indicates if cache is direct-mapped or fully-associative
     * @param cacheLines: int - Number of cache lines
     * @param cacheLineSize: int - Size of cache line in byte
     * @param cacheLatency: int - Latency of fetching data from cache in cycles
     * @param memoryLatency: int - Latency of fetching data from memory in cycles
     * @param numRequests: size_t - Number of requests for the simulation
     * @param requests: Request* - Request objects for the simulation
     * Initializes Cache unit module
     * Assignment of process() as SC_METHOD
     * Sensitivity for clk signals
     */
    CPU_UNIT(sc_module_name name, int cycles, bool isDirectMapped, int cacheLines, int cacheLineSize, int cacheLatency, int memoryLatency,
             size_t numRequests, Request *requests) :
        sc_module(name), cycles(cycles), isDirectMapped(isDirectMapped), cacheLines(cacheLines), cacheLineSize(cacheLineSize),
        cacheLatency(cacheLatency), memoryLatency(memoryLatency), numRequests(numRequests), requests(requests), elapsed_cycles(0), hits(0), misses(0), earlyFinished(false){
        int offset_bits = log2(cacheLineSize/4);
        int index_bits = log2(cacheLines);
        cache_unit = new Cache_Unit("cache_unit",cacheLineSize, cacheLines, memoryLatency, cacheLatency, offset_bits,
                                                   index_bits, isDirectMapped);

        cache_unit->addr_in.bind(address);
        cache_unit->data_in.bind(data_in);
        cache_unit->data_out.bind(data_out);
        cache_unit->we_in.bind(we);
        cache_unit->hit_out(hit);

        SC_THREAD(process);
        sensitive << clk.pos();
    }

    /**
     * CPU unit destructor
     * Cleans up dynamically allocated memory
     */
    ~CPU_UNIT() {
        delete cache_unit;
    }

    /**
     * SystemC process method
     * Executes request by request with the cache unit until no more cycles are left or all requests are processes
     */
    void process() {
        for (int i = 0; i < numRequests; ++i) {
            std::cout << "Processing address: " << requests[i].addr << std::endl;
            we.write(requests[i].we);
            address = requests[i].addr;
            if (requests[i].we) {
                data_in = requests[i].data;
            }

            wait(10,SC_NS);

            std::cout << "Result: " << data_out << std::endl;

            int old_cycles = elapsed_cycles;

            if (requests[i].we && hit.read()) {
                elapsed_cycles += cacheLatency + cacheLatency + memoryLatency;
            } else if (!requests[i].we && hit.read()) {
                elapsed_cycles += cacheLatency;
            } else if (requests[i].we && !hit.read()) {
                elapsed_cycles += cacheLatency + memoryLatency + cacheLatency + memoryLatency;
            } else {
                elapsed_cycles += cacheLatency + memoryLatency + cacheLatency;
            }

            if (elapsed_cycles > cycles) {
                // Rollback if the last operation took too long
                elapsed_cycles = old_cycles;
                earlyFinished = true;
                return;
            }

            if (hit.read()) {
                hits++;
            } else {
                misses++;
            }

            if (!requests[i].we) {
                requests[i].data = data_out.read();
            }

            wait();
        }
    }
};

#endif // CPU_UNIT_HPP
