#include <systemc.h>
#include "sc_modules/cpu_unit.h"
#include "sc_modules/cache_unit.h"
#include "project.h"


void run_simulation (size_t numRequests ,struct Request* requests){
    sc_signal<sc_uint<32>> address_sig;
    sc_signal<sc_uint<8>> data_sig;
    sc_signal<sc_uint<1>> we_sig;
    sc_signal<sc_uint<8>> read_result_in_sig;
    sc_signal<sc_uint<32>> address_out_sig;
    sc_signal<sc_uint<8>> data_out_sig;
    sc_signal<sc_uint<1>> we_out_sig;
    sc_signal<sc_uint<8>> read_result_out_sig;

    CPU_unit cpu_unit("CPU_unit");
    cpu_unit.address_in(address_sig);
    cpu_unit.data_in(data_sig);
    cpu_unit.we_in(we_sig);
    cpu_unit.read_result_in(read_result_in_sig);
    cpu_unit.address_out(address_out_sig);
    cpu_unit.data_out(data_out_sig);
    cpu_unit.we_out(we_out_sig);
    cpu_unit.read_result_out(read_result_out_sig);

    cache_unit cache_unit("cache_unit");
    cache_unit.we(we_out_sig);
    cache_unit.addr(address_out_sig);
    cache_unit.data(data_out_sig);
    cache_unit.read_out(read_result_in_sig);

    sc_start(10, SC_NS);

    for (size_t i = 0; i < numRequests; ++i) {
        address_sig.write(requests[i].addr);
        data_sig.write(requests[i].data);
        we_sig.write(requests[i].we);

        sc_start(100, SC_NS);

        std::cout << "Address: " << requests[i].addr << " Read Result: " << read_result_out_sig.read() << std::endl;
    }

    
}

// sc_main function
int sc_main(int argc, char* argv[]) {
    sc_signal<sc_uint<32>> address_sig;
    sc_signal<sc_uint<8>> data_sig;
    sc_signal<sc_uint<1>> we_sig;
    sc_signal<sc_uint<8>> read_result_in_sig;
    sc_signal<sc_uint<32>> address_out_sig;
    sc_signal<sc_uint<8>> data_out_sig;
    sc_signal<sc_uint<1>> we_out_sig;
    sc_signal<sc_uint<8>> read_result_out_sig;

    CPU_unit cpu_unit("CPU_unit");
    cpu_unit.address_in(address_sig);
    cpu_unit.data_in(data_sig);
    cpu_unit.we_in(we_sig);
    cpu_unit.read_result_in(read_result_in_sig);
    cpu_unit.address_out(address_out_sig);
    cpu_unit.data_out(data_out_sig);
    cpu_unit.we_out(we_out_sig);
    cpu_unit.read_result_out(read_result_out_sig);

    sc_start(1, SC_NS); // Initialize simulation

    // Example array of addresses to loop over
    sc_uint<32> addresses[] = {0x00000000, 0x00000004, 0x00000008, 0x0000000C};

    // Loop over the addresses
    for (int i = 0; i < 4; ++i) {
        address_sig.write(addresses[i]);
        we_sig.write(0);
        data_sig.write(0);
        
        // Run simulation for one cycle to propagate the signals
        sc_start(1, SC_NS);

        // Read and print the result from the read_result_out signal
        std::cout << "Address: " << addresses[i] << " Read Result: " << read_result_out_sig.read() << std::endl;
    }

    return 0;
}