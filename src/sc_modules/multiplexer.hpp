#ifndef MULTIPLEXER_HPP
#define MULTIPLEXER_HPP

#include <systemc>
using namespace sc_core;

SC_MODULE(TAG_MULTIPLEXER) {

    // Input
    sc_in<bool> we;
    sc_vector<sc_in<int>> tag_in_read;
    sc_vector<sc_in<int>> tag_in_write;
    
    // Output
    sc_vector<sc_out<int>> tag_out;

    // Process method
    void process() {
        if(we.read()){
            for (unsigned i = 0; i < tag_in_write.size(); ++i) {
                tag_out[i].write(tag_in_write[i].read());
            }
        } else{
            for (unsigned i = 0; i < tag_in_read.size(); ++i) {
                tag_out[i].write(tag_in_read[i].read());
            }
        }
    }

    SC_HAS_PROCESS(TAG_MULTIPLEXER);

    TAG_MULTIPLEXER(sc_module_name name, unsigned cachelines_param)
        : sc_module(name), 
          tag_in_read("tag_in", cachelines_param),
          tag_in_write("tag_in", cachelines_param),
          tag_out("tag_out", cachelines_param)
    {
        SC_METHOD(process);
        sensitive << tag_in_read << tag_in_write;
    }
};

SC_MODULE(ADDR_MULTIPLEXER) {

    // Input
    sc_in<bool> we;
    sc_in<sc_uint<32>> addr_in_read;
    sc_in<sc_uint<32>> addr_in_write;
    
    // Output
    sc_out<int> addr_out;

    // Process method
    void process() {
        if(we.read()){
            addr_out.write(addr_in_write.read());
        } else{
            addr_out.write(addr_in_read.read());
        }
    }

    SC_HAS_PROCESS(ADDR_MULTIPLEXER);

    ADDR_MULTIPLEXER(sc_module_name name)
        : sc_module(name), 
    {
        SC_METHOD(process);
        sensitive << addr_in_read << addr_in_write;
    }
};

#endif // MULTIPLEXER_HPP