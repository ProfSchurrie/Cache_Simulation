#ifndef ADDR_SPLITTER_HPP
#define ADDR_SPLITTER_HPP

#include <systemc>
using namespace sc_core;

SC_MODULE(ADDR_SPLITTER) {

    // Input
    sc_in<int> addr;
    sc_in<int> index_length;
    sc_in<int> offset_length;
    
    // Output
    sc_out<int> index_bits;
    sc_out<int> tag_bits;
    sc_out<int> offset_bits;


    // Process method
    void process() {
        tag_bits.write(addr.read().range(31, offset_length.read() + index_length.read()));
        index_bits.write(addr_in.read().range(offset_length.read() + index_length.read() - 1, offset_length.read()));
        offset_bits.write(addr_in.read().range(offset_length.read() - 1, 0));
    }

    SC_HAS_PROCESS(TAG_MULTIPLEXER);

    TAG_MULTIPLEXER(sc_module_name name)
        : sc_module(name),
    {
        SC_METHOD(process);
        sensitive << addr << index_length << offset_length;
    }
};

#endif