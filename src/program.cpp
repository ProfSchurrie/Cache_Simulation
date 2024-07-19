#include <systemc>
#include "project.hpp"
#include "program.hpp"
#include "sc_modules/cpu_unit.hpp"

extern "C" struct Result run_simulation(int cycles, int directMapped, unsigned cacheLines, unsigned cacheLineSize,
                                        unsigned cacheLatency, unsigned memoryLatency, size_t numRequests,
                                        struct Request requests[], const char *tracefile) {
    sc_clock clk("clk", sc_time(1, SC_NS));

    CPU_UNIT cpu_unit("cpu_unit", cycles, directMapped != 0, cacheLines, cacheLineSize, cacheLatency, memoryLatency,
                                     numRequests, requests);
    cpu_unit.clk.bind(clk);

    sc_start(cycles * 1, SC_NS);

    // Construct the result structure
    Result res;
    // Populate res with meaningful data here
    return res;
}

int sc_main(int argc, char *argv[]) {
    Request requests[22] = {
        {5, 55, 1},
        {14, 0, 1}, // Write to address 0x00000004
        {15, 1, 1}, // Write to address 0x00000008
        {16, 0, 1}, // Write to address 0x0000000C
        {17, 0, 1}, // Write to address 0x00000010
        {18, 0, 1}, // Write to address 0x00000014
        {19, 1, 1}, // Write to address 0x00000018
        {20, 1, 1}, // Write to address 0x0000001C
        {21, 1, 1}, // Write to address 0x00000020
        {22, 0, 1}, // Write to address 0x00000024
        {23, 1, 1}, // Write to address 0x00000024
        {24, 0, 1}, // Write to address 0x00000024
        {25, 1, 1}, // Write to address 0x00000024
        {26, 1, 1}, // Write to address 0x00000024
        {27, 0, 1}, // Write to address 0x00000024
        {28, 1, 1}, // Write to address 0x00000024
        {29, 1, 1}, // Write to address 0x00000024
        {30, 1, 1}, // Write to address 0x00000024
        {31, 0, 1}, // Write to address 0x00000024
        {32, 0, 1}, // Write to address 0x00000024
        {33, 1, 1}, // Write to address 0x00000024

        {5, 0x0, 0}, // Read from address 0x00000004
    };
    run_simulation(100000, 1, 16, 8, 20, 100, 22, requests, nullptr);

    return 0;
}