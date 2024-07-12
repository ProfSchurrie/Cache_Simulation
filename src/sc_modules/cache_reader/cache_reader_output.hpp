#ifndef CACHE_READER_OUTPUT_HPP
#define CACHE_READER_OUTPUT_HPP

#include <systemc>
#include <cmath>
using namespace sc_core;

template <int cacheline_size_bits>
SC_MODULE(output) {
    // Input signals
    sc_in<bool> cache_hit;
    sc_in<sc_uint<32>> addr_in;
    sc_in<sc_uint<cacheline_size_bits>> cacheline;
    sc_in<sc_uint<cacheline_size_bits>> memline;
    
    // Output signal
    sc_out<sc_uint<32>> data;
    sc_out<bool> cache_hit_out;
    sc_out<sc_uint<cacheline_size_bits>> write_line;

    // Parameters
    unsigned offset_bits;
    unsigned line_bits;
    unsigned memorylatancy;

    void process() {
        int offset = addr_in.read().range(offset_bits-1, 0);
        if(cache_hit.read()){
            data.write(cacheline.read().range(32*(offset+1) - 1,32*offset));
        } else{
            next_trigger(memorylatancy, SC_NS);
            data.write(memline.read().range(32*(offset+1) - 1,32*offset));
            write_line.write(memline.read());
        }
        cache_hit_out.write(cache_hit.read());
    }

    SC_HAS_PROCESS(output);

    output(sc_module_name name, unsigned cacheline_size_in_bytes, unsigned cachelines_param, unsigned memorylatancy_param) : sc_module(name),
    offset_bits(log2(cacheline_size_in_bytes/4)), line_bits(log2(cachelines_param)), memorylatancy(memorylatancy_param){
        SC_METHOD(process);
        sensitive << cache_hit << addr_in << cacheline << memline;
    }
};

#endif // CACHE_READER_OUTPUT_HPP