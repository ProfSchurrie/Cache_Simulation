#ifndef CACHE_UNIT_HPP
#define CACHE_UNIT_HPP

#include <systemc.h>
using namespace sc_core;

template<bool direct_mapped>
template<int cacheline_size>
template<int cacheline_amount>
SC_MODULE(cache_unit) {
    // Input signals
    sc_in<sc_uint<1>> we_in;
    sc_in<sc_uint<32>> addr_in;
    sc_in<sc_uint<32>> data_in;
    sc_in<sc_uint<32>> read_in;
    
    // Output signal
    sc_out<sc_uint<1>> we_out;
    sc_out<sc_uint<32>> addr_out;
    sc_out<sc_uint<32>> data_out;
    sc_out<sc_uint<32>> read_out;

    // Process method
    void process() {
        address_out.write(address_in.read());
        data_out.write(data_in.read());
        we_out.write(we_in.read());
        read_out.write(read_in.read());
    }

    // Constructor
    SC_CTOR(cache_unit) {
        if (direct_mapped) {
            for (int i = 0; i < cacheline_amount; i++) {

            }
        }
        SC_METHOD(process);
        sensitive << we << addr << data;
    }
};

#endif // CACHE_UNIT_HPP