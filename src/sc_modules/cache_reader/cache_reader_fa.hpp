#ifndef CACHE_READER_FA_HPP
#define CACHE_READER_FA_HPP

#include <systemc>
#include <cmath>
using namespace sc_core;

SC_MODULE(cache_reader_fa) {
    // Input signals
    sc_in<sc_uint<1>> we_in;
    sc_in<sc_uint<32>> addr_in;
    
    // Output signal
    sc_vector<sc_out<int>> read_out;
    sc_out<sc_uint<32>> addr_out;

    // Parameters
    unsigned offset_bits;

    void process() {
        sc_uint<32> address = addr_in.read();
        int tag = address.range(31, offset_bits);
        
        for (unsigned i = 0; i < read_out.size(); ++i) {
            read_out[i].write(tag);
        }
        
        addr_out.write(address);
    }

    SC_HAS_PROCESS(cache_reader_fa);

    cache_reader_fa(sc_module_name name, unsigned cacheline_size_in_bytes, unsigned cachelines_param)
        : sc_module(name), 
          offset_bits(static_cast<unsigned>(std::log2(cacheline_size_in_bytes/4))), 
          read_out("read_out", cachelines_param) // Initialize read_out vector with size of cachelines_param
    {
        SC_METHOD(process);
        sensitive << we_in << addr_in;
    }
};

template <int cacheline_size_in_bits>
SC_MODULE(cache_read_out_fa) {
    // Input signals
    sc_in<sc_uint<32>> addr_in;
    sc_vector<sc_in<sc_uint<cacheline_size_in_bits>>> read_in;
    sc_vector<sc_in<bool>> cache_hits;
    
    // Output signal
    sc_out<sc_uint<32>> addr_out;
    sc_out<sc_uint<cacheline_size_in_bits>> cacheline;
    sc_out<bool> cache_hit_out;


    // Parameters
    unsigned offset_bits;
    void process() {
        bool hit = false;
        for(int i = 0;i < cache_hits.size();i++){
            if(cache_hit[i]){
                cacheline.write(read_in[i].read());
                hit = true;
            }
        }
        addr_out.write(addr_in.read());
        cache_hit_out.write(hit);
    }

    SC_HAS_PROCESS(cache_read_out_fa);

    cache_read_out_fa(sc_module_name name, unsigned cacheline_size_in_bytes, unsigned cachelines_param) : sc_module(name),
    offset_bits(log2(cacheline_size_in_bytes/4)), read_in("read_in", cachelines_param)
    cache_hits("cache_hits", cachelines_param){
        SC_METHOD(process);
        sensitive << addr_in;
    }
};

#endif // CACHE_READER_HPP