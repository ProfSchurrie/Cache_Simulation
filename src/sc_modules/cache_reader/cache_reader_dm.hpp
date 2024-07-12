#ifndef CACHE_READER_DM_HPP
#define CACHE_READER_DM_HPP

#include <systemc>
#include <cmath> // for std::log2
using namespace sc_core;

SC_MODULE(cache_reader) {
    // Input signals
    sc_in<bool> we_in;
    sc_in<sc_uint<32>> addr_in;
    
    // Output signal
    sc_vector<sc_out<int>> read_out;

    // Parameters
    unsigned offset_bits;
    unsigned line_bits;

    void process() {
        if(!we_in.read()){
            sc_uint<32> address = addr_in.read();
            sc_uint<32> line = address.range(offset_bits + line_bits - 1, offset_bits);
            int tag = address.range(31, offset_bits);
            
            for (unsigned i = 0; i < read_out.size(); ++i) {
                read_out[i].write(0);
            }
            
            if (line < read_out.size()) {
                read_out[line].write(tag);
            }
        }
    }

    SC_HAS_PROCESS(cache_reader);

    cache_reader(sc_module_name name, unsigned cacheline_size_in_bytes, unsigned cachelines_param)
        : sc_module(name), 
          offset_bits(static_cast<unsigned>(std::log2(cacheline_size_in_bytes/4))), 
          line_bits(static_cast<unsigned>(std::log2(cachelines_param))),
          read_out("read_out", cachelines_param) // Initialize read_out vector with size of cachelines_param
    {
        SC_METHOD(process);
        sensitive << we_in << addr_in;
    }
};

template <int cacheline_size_in_bits>
SC_MODULE(cache_read_out) {
    // Input signals
    sc_in<sc_uint<32>> addr_in;
    sc_vector<sc_in<sc_uint<cacheline_size_in_bits>>> read_in;
    sc_vector<sc_in<bool>> cache_hits;
    
    // Output signal
    sc_out<sc_uint<cacheline_size_in_bits>> cacheline;
    sc_out<bool> cache_hit_out;
    sc_out<sc_uint<32>> addr_out;


    // Parameters
    unsigned offset_bits;
    unsigned line_bits;

    void process() {
        std::cout << "offset_bits: " << offset_bits << std::endl;
        std::cout << "line_bits: " << line_bits << std::endl;
        int line = addr_in.read().range(offset_bits+line_bits-1, offset_bits);
        bool cache_hit = cache_hits[line];
        cacheline.write(read_in[line].read());
        cache_hit_out.write(cache_hit.read());
        if(!cache_hit){
            addr_out.write(addr_in.read());
        }
    }

    SC_HAS_PROCESS(cache_read_out);

    cache_read_out(sc_module_name name, unsigned cacheline_size_in_bytes, unsigned cachelines_param) : sc_module(name),
    offset_bits(log2(cacheline_size_in_bytes/4)), line_bits(log2(cachelines_param)), read_in("read_in", cachelines_param)
    cache_hits("cache_hits", cachelines_param){
        SC_METHOD(process);
        sensitive << addr_in;
    }
};

#endif // CACHE_READER_DM_HPP