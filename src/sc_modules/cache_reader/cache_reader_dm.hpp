#ifndef CACHE_READER_DM_HPP
#define CACHE_READER_DM_HPP

#include <systemc>
#include <cmath> // for std::log2
using namespace sc_core;

template <int cacheline_size_in_bits>
SC_MODULE(cache_reader) {
    // Input signals
    sc_in<bool> we_in;
    sc_in<sc_uint<32>> addr_in;
    sc_vector<sc_in<sc_uint<32>>> read_in;
    sc_vector<sc_in<bool>> cache_hits;
    
    // Output signal
    sc_vector<sc_out<int>> read_out;
    sc_out<sc_uint<32>> addr_out;
    sc_out<sc_uint<32>> data_out;
    sc_out<sc_uint<1>> we_out;

    // Parameters
    unsigned offset_bits;
    unsigned line_bits;

    void process() {
        if(!we_in.read()){
            sc_uint<32> address = addr_in.read();
            int index = address.range(offset_bits + line_bits - 1, offset_bits);
            int offset = addr_in.read().range(offset_bits-1, 0);
            int tag = address.range(31, offset_bits + line_bits);
            
            for (unsigned i = 0; i < read_out.size(); ++i) {
                read_out[i].write(0);
            }
            
            if (index < read_out.size()) {
                read_out[index].write(tag);
            }

            sc_vector<sc_uint<32>> cacheline = cache_lines[index].read_in;
            bool cache_hit = cache_hits[index];
            if(!cache_hit){
                addr_out.write(addr_in.read());
                we_out.write(0);
                next_trigger(memorylatancy, SC_NS);
                data_out.write(memline.read().range(32*(offset+1) - 1,32*offset));
                cache_lines[index].update();
            } else{
                next_trigger(cachelatancy, SC_NS);
                data_out.write(cacheline[offset]);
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

#endif // CACHE_READER_DM_HPP