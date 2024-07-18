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
    Request requests[19] = {
        {0x00000004, 0xCAFFE, 1},
        {0x00000004, 0xCAFEBABE, 1}, // Write to address 0x00000004
        {0x00000005, 0x12345678, 1}, // Write to address 0x00000008
        {0x0000000C, 0x87654321, 1}, // Write to address 0x0000000C
        {0x00000010, 0xABCDEF01, 1}, // Write to address 0x00000010
        {0x00000014, 0x01020304, 1}, // Write to address 0x00000014
        {0x00000018, 0x11223344, 1}, // Write to address 0x00000018
        {0x0000001C, 0x55667788, 1}, // Write to address 0x0000001C
        {0x00000020, 0x99AABBCC, 1}, // Write to address 0x00000020
        {0x00000024, 0xDDEEFF00, 1}, // Write to address 0x00000024

        {0x00000004, 0x0, 0}, // Read from address 0x00000004
        {0x00000005, 0x0, 0}, // Read from address 0x00000008
        {0x0000000C, 0x0, 0}, // Read from address 0x0000000C
        {0x00000010, 0x0, 0}, // Read from address 0x00000010
        {0x00000014, 0x0, 0}, // Read from address 0x00000014
        {0x00000018, 0x0, 0}, // Read from address 0x00000018
        {0x0000001C, 0x0, 0}, // Read from address 0x0000001C
        {0x00000020, 0x0, 0}, // Read from address 0x00000020
        {0x00000024, 0x0, 0}  // Read from address 0x00000024
    };
    run_simulation(100000, 0, 4, 8, 20, 100, 19, requests, nullptr);

    return 0;
}
