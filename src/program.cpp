#include <systemc>
#include "sc_modules/cpu_unit.hpp"
#include "sc_modules/cache_unit/cache_unit.hpp"
#include "project.hpp"

void run_simulation(int cycles,
                    int directMapped,
                    unsigned cacheLines,
                    unsigned cacheLineSize,
                    unsigned cacheLatency,
                    unsigned memoryLatency,
                    size_t numRequests,
                    struct Request requests[],
                    const char *tracefile) {
    // Create and configure simulation units
    CPU_unit cpu("cpu");
    Cache_Unit<4> cache_unit("cache_unit", cacheLines, memoryLatency, cacheLatency, log2(cacheLineSize / 4), log2(cacheLines));

    // Declare signals
    sc_signal<sc_uint<32>> addr;
    sc_signal<sc_uint<32>> data;
    sc_signal<bool> we;

    // Bind signals to units
    cpu.address_out(addr);
    cpu.data_out(data);
    cpu.we_out(we);

    cache_unit.addr_in(addr);
    cache_unit.data_in(data);
    cache_unit.we_in(we);
    cpu.read_result_in(cache_unit.data_out);

    // Start the simulation
    sc_start(SC_ZERO_TIME); // Initialize the simulation kernel

    for (int i = 0; i < numRequests; i++) {
        std::cout << "request: " << requests[i].we << " addr: " << requests[i].addr << " data: " << requests[i].data << std::endl;

        // Write to signals
        addr.write(requests[i].addr);
        data.write(requests[i].data);
        we.write(requests[i].we);

        // Run the simulation for one cycle or an appropriate time step
        sc_start(1, SC_NS); // Adjust time unit as needed

        if (!requests[i].we) {
            std::cout << "read result: " << cpu.read_result_out.read() << std::endl;
        }
    }

    // Finalize simulation
    sc_stop();
}
// sc_main function
int sc_main(int argc, char* argv[]) {
    Request requests[50] = {
        {0x1000, 0xAAAA, 0},
        {0x1004, 0xBBBB, 1},
        {0x1008, 0xCCCC, 0},
        {0x100C, 0xDDDD, 1},
        {0x1010, 0xEEEE, 0},
        {0x1014, 0xFFFF, 1},
        {0x1018, 0x1111, 0},
        {0x101C, 0x2222, 1},
        {0x1020, 0x3333, 0},
        {0x1024, 0x4444, 1},
        {0x1028, 0x5555, 0},
        {0x102C, 0x6666, 1},
        {0x1030, 0x7777, 0},
        {0x1034, 0x8888, 1},
        {0x1038, 0x9999, 0},
        {0x103C, 0xAAAA, 1},
        {0x1040, 0xBBBB, 0},
        {0x1044, 0xCCCC, 1},
        {0x1048, 0xDDDD, 0},
        {0x104C, 0xEEEE, 1},
        {0x1050, 0xFFFF, 0},
        {0x1054, 0x1111, 1},
        {0x1058, 0x2222, 0},
        {0x105C, 0x3333, 1},
        {0x1060, 0x4444, 0},
        {0x1064, 0x5555, 1},
        {0x1068, 0x6666, 0},
        {0x106C, 0x7777, 1},
        {0x1070, 0x8888, 0},
        {0x1074, 0x9999, 1},
        {0x1078, 0xAAAA, 0},
        {0x107C, 0xBBBB, 1},
        {0x1080, 0xCCCC, 0},
        {0x1084, 0xDDDD, 1},
        {0x1088, 0xEEEE, 0},
        {0x108C, 0xFFFF, 1},
        {0x1090, 0x1111, 0},
        {0x1094, 0x2222, 1},
        {0x1098, 0x3333, 0},
        {0x109C, 0x4444, 1},
        {0x10A0, 0x5555, 0},
        {0x10A4, 0x6666, 1},
        {0x10A8, 0x7777, 0},
        {0x10AC, 0x8888, 1},
        {0x10B0, 0x9999, 0},
        {0x10B4, 0xAAAA, 1},
        {0x10B8, 0xBBBB, 0},
        {0x10BC, 0xCCCC, 1},
        {0x10C0, 0xDDDD, 0}
    };
    run_simulation(100,1,8,4,20,100,50,requests,nullptr);
    return 0;
}