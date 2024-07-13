#include <systemc.h>
#include "sc_modules/cpu_unit.hpp"
#include "sc_modules/cache_unit/cache_unit.hpp"
#include "project.hpp"



void run_simulation(int cycles ,
int directMapped ,
unsigned cacheLines ,
unsigned cacheLineSize ,
unsigned cacheLatency ,
unsigned memoryLatency ,
size_t numRequests ,
struct Request requests [] ,
const char * tracefile) {
    CPU_unit cpu = CPU_unit("cpu");
    Cache_Unit<cacheLineSize> cache_unit = Cache_Unit<cacheLineSize>("cache_unit", 
    cacheLines, memoryLatency, cacheLatency, log2(cacheLineSize/4), log2(cacheLines));
    cache_unit.we_in(cpu.we_out);
    cache_unit.addr_in(cpu.address_out);
    cache_unit.data_in(data_out);
    cpu.read_result_in(cache_unit.read_result_out);
    sc_signal<sc_uint<32>> addr;
    sc_signal<sc_uint<32>> data;
    sc_signal<bool> we;
    for(int i = 0; i < numRequests; i++){
        std::cout << "request: " << requests[i].we << " addr: " << requests[i].addr << " data: " << requests[i].data;
        addr.write(requests[i].addr);
        data.write(requests[i].data);
        we.write(requests[i].we);
        wait(SC_ZERO_TIME);
        if(!requests[i].we){
            std::cout << "read result: " << cpu.read_result_out.read();
        }
    }
}

// sc_main function
int sc_main(int argc, char* argv[]) {
    return 0;
}