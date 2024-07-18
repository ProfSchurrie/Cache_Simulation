#ifndef CPU_UNIT_HPP
#define CPU_UNIT_HPP

#include <systemc.h>
#include "../project.hpp"
#include "./cache_unit/cache_unit.hpp"

//template <int cacheLineSize>
SC_MODULE(CPU_UNIT) {
    sc_in<bool> clk;

    sc_signal<sc_dt::sc_uint<32>> address, data_in, data_out;
    sc_signal<bool> we;

    int cycles;
    bool isDirectMapped;
    int cacheLines;
    int cacheLatency;
    int memoryLatency;
    int cacheLineSize;
    size_t numRequests;
    Request *requests;
    Cache_Unit *cache_unit;

    SC_CTOR(CPU_UNIT);

    CPU_UNIT(sc_module_name name, int cycles, bool isDirectMapped, int cacheLines, int cacheLineSize, int cacheLatency, int memoryLatency,
             size_t numRequests, Request *requests) :
        sc_module(name), cycles(cycles), isDirectMapped(isDirectMapped), cacheLines(cacheLines), cacheLineSize(cacheLineSize),
        cacheLatency(cacheLatency), memoryLatency(memoryLatency), numRequests(numRequests), requests(requests) {
        int offset_bits = log2(cacheLineSize/4);
        int index_bits = log2(cacheLines);
        cache_unit = new Cache_Unit("cache_unit",cacheLineSize, cacheLines, memoryLatency, cacheLatency, offset_bits,
                                                   index_bits, isDirectMapped);

        cache_unit->addr_in.bind(address);
        cache_unit->data_in.bind(data_in);
        cache_unit->data_out.bind(data_out);
        cache_unit->we_in.bind(we);

        SC_THREAD(update);
        sensitive << clk.pos();
    }

    void update() {
        for (int i = 0; i < numRequests; ++i) {
            std::cout << "Processing address: " << requests[i].addr << std::endl;
            we.write(requests[i].we);
            address = requests[i].addr;
            if (requests[i].we) {
                data_in = requests[i].data;
            }

            wait(10,SC_NS);

            std::cout << "Result: " << data_out << std::endl;

            if (!requests[i].we) {
                requests[i].data = data_out.read();
            }

            wait();
        }
    }
};

#endif // CPU_UNIT_HPP
