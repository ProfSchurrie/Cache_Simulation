#include <systemc.h>
#include "sc_modules/cpu_unit.hpp"
#include "sc_modules/cache_unit/cache_unit_dm.hpp"
#include "project.hpp"



void run_simulation(size_t numRequests, Request* requests) {
    sc_signal<sc_uint<32>> address_sig;
    sc_signal<sc_uint<32>> data_sig;
    sc_signal<sc_uint<1>> we_sig;
    sc_signal<sc_uint<32>> read_result_sig;
    sc_signal<sc_uint<32>> address_out_sig;
    sc_signal<sc_uint<32>> data_out_sig;
    sc_signal<sc_uint<1>> we_out_sig;

    CPU_unit cpu_unit("CPU_unit");
    cpu_unit.address_in(address_sig);
    cpu_unit.data_in(data_sig);
    cpu_unit.we_in(we_sig);
    cpu_unit.read_result_in(read_result_sig); // Read from the cache
    cpu_unit.address_out(address_out_sig);
    cpu_unit.data_out(data_out_sig);
    cpu_unit.we_out(we_out_sig);

    //cache_unit cache_unit("cache_unit");
    //cache_unit.we(we_out_sig);
    //cache_unit.addr(address_out_sig);
    //cache_unit.data(data_out_sig);
    //cache_unit.read_out(read_result_sig); // Write to the read result signal

    cache_unit_dm cache_unit("test", 1337, 42);


    sc_start(10, SC_NS);

    for (size_t i = 0; i < numRequests; ++i) {
        address_sig.write(requests[i].addr);
        data_sig.write(requests[i].data);
        we_sig.write(requests[i].we);

        sc_start(100, SC_NS);

        std::cout << "Address: " << requests[i].addr << " Read Result: " << read_result_sig.read() << std::endl;
    }
}

// sc_main function
int sc_main(int argc, char* argv[]) {

    // Example array of addresses to loop over
    uint32_t addresses[] = {0x00000000, 0x00000004, 0x00000008, 0x0000000C};
    uint32_t data[] = {0x00000001, 0x00000020, 0x00000002, 0x0000500C};

    Request requests[8];

    // Loop over the addresses
    for (int i = 0; i < 4; ++i) {
        requests[2*i] = {addresses[i], data[i], 1};
        requests[2*i + 1] = {addresses[i], data[i], 0};
    }

    run_simulation(8, requests);

    return 0;
}