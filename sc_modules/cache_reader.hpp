#ifndef CACHE_READER_HPP
#define CACHE_READER_HPP

#include <systemc.h>
#include "project.h"

SC_MODULE(cache_reader) {
    // Input signals
    sc_in<sc_uint<1>> we_in;
    sc_in<sc_uint<32>> addr_in;
    
    // Output signal
    sc_vector<sc_out<sc_uint<1>>> read_out;
    sc_out<sc_uint<32>> addr_out;

    // Parameters
    unsigned cacheline_size;
    unsigned cachelines;

    void process() {
        sc_uint<cachelines> line = addr_in.read().range(cacheline_size+cachelines-1, cacheline_size-1);
        for (auto& read : read_out) {
            read.write(0);
        }
        read_out[line].write(1);
        addr_out.write(addr_in.read());
    }

    SC_HAS_PROCESS(cache_reader);

    cache_reader(sc_module_name name, unsigned cacheline_size_param, unsigned cachelines_param) : sc_module(name),
    cacheline_size(log2(cacheline_size_param/4)), cachelines(log2(cachelines_param)){
        SC_METHOD(process);
        sensitive << we_in;
    }
};

template <int cacheline_size_bits>
SC_MODULE(cache_read_out) {
    // Input signals
    sc_in<sc_uint<32>> addr_in;
    sc_vector<sc_in<sc_uint<cacheline_size_bits>>> read_in;
    
    // Output signal
    sc_out<sc_uint<32>> addr_out;
    sc_in<sc_uint<1>> cache_hit;


    // Parameters
    unsigned cacheline_size;
    unsigned cachelines;

    void process() {
        sc_uint<cachelines> line = addr_in.read().range(cacheline_size+cachelines-1, cacheline_size-1);
        //sc_uint<32 - cachelines - cacheline_size> tag = 
    }

    SC_HAS_PROCESS(cache_read_out);

    cache_read_out(sc_module_name name, unsigned cacheline_size_param, unsigned cachelines_param) : sc_module(name),
    cacheline_size(log2(cacheline_size_param/4)), cachelines(log2(cachelines_param)){
        SC_METHOD(process);
        sensitive << addr_in;
    }
};

#endif // CACHE_READER_HPP