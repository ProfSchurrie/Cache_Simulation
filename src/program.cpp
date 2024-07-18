#include <systemc>
#include "project.hpp"
#include "sc_modules/cpu_unit.hpp"

void run_simulation_with_template(int cycles, int directMapped, unsigned cacheLines, unsigned cacheLineSize, unsigned cacheLatency,
                                  unsigned memoryLatency, size_t numRequests, struct Request requests[],
                                  const char *tracefile) {
    sc_clock clk("clk", sc_time(1, SC_NS));

    CPU_UNIT cpu_unit("cpu_unit", cycles, directMapped != 0, cacheLines, cacheLineSize, cacheLatency, memoryLatency,
                                     numRequests, requests);
    cpu_unit.clk.bind(clk);

    sc_start(cycles * 1, SC_NS);
}

void run_simulation(int cycles, int directMapped, unsigned cacheLines, unsigned cacheLineSize, unsigned cacheLatency,
                    unsigned memoryLatency, size_t numRequests, struct Request requests[], const char *tracefile) {
    // TODO: Replace 32 with cacheLineSize
    run_simulation_with_template(cycles, directMapped, cacheLines,cacheLineSize, cacheLatency, memoryLatency, numRequests,
                                     requests, tracefile);
}

int sc_main(int argc, char *argv[]) {
    Request requests[3] = {
        {0x1009, 0xAAAA, 1},
        {0x2004, 0xBBBB, 1},
        {0x1009, 0xCCCC, 0},
    };
    run_simulation(100, 1, 8, 16, 20, 100, 3, requests, nullptr);

    return 0;
}
