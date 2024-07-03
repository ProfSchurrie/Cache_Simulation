#ifndef CACHE_READER_HPP
#define CACHE_READER_HPP

#include <systemc>

SC_MODULE(cache_reader) {
    // Input signals
    sc_in<sc_uint<1>> we_in;
    sc_in<sc_uint<32>> addr_in;
    
    // Output signal
    sc_vector<sc_out<sc_uint<1>>> read_out;
    sc_out<sc_uint<32>> addr_out;

    // Parameters
    unsigned offset_bits;
    unsigned cachelines;

    void process() {
        sc_uint<cachelines> line = addr_in.read().range(offset_bits+cachelines-1, offset_bits);
        for (auto& read : read_out) {
            read.write(0);
        }
        read_out[line].write(1);
        addr_out.write(addr_in.read());
    }

    SC_HAS_PROCESS(cache_reader);

    cache_reader(sc_module_name name, unsigned cacheline_size_param, unsigned cachelines_param) : sc_module(name),
    offset_bits(log2(cacheline_size_param/4)), cachelines(log2(cachelines_param)){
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
    sc_out<sc_uint<1>> cache_hit;
    sc_out<sc_uint<cacheline_size_bits>> read_out;


    // Parameters
    unsigned offset_bits; // Number of bits allocated to offset
    unsigned cachelines;

    void process() {
        sc_uint<cachelines> line = addr_in.read().range(offset_bits+cachelines-1, offset_bits);
        sc_uint<32 - cachelines - offset_bits> tag = addr_in.read().range(31, offset_bits+cachelines);
        sc_uint<32 - cachelines - offset_bits> recieved_tag = read_in[line].read().range(31 - offset_bits - cachelines, 0); // TODO
        if(tag == recieved_tag){
            cache_hit.write(1);
        }else{
            cache_hit.write(0);
        }
        addr_out.write(addr_in.read());
        read_out.write(read_in[line].read());
        
    }

    SC_HAS_PROCESS(cache_read_out);

    cache_read_out(sc_module_name name, unsigned cacheline_size_param, unsigned cachelines_param) : sc_module(name),
    offset_bits(log2(cacheline_size_param/4)), cachelines(log2(cachelines_param)){
        SC_METHOD(process);
        sensitive << addr_in;
    }
};

#endif // CACHE_READER_HPP