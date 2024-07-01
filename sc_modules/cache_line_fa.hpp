#ifndef CACHE_LINE_FA_HPP
#define CACHE_LINE_FA_HPP

#include <systemc.h>
using namespace sc_core;

//cache_line_width in bits
template<int cache_line_width>
SC_MODULE(CACHE_LINE_FA) {

    // Input
    sc_in<bool> we;
    sc_in<int> tag_in;
    sc_in<sc_uint<cache_line_width>> data_in;
    
    // Output
    sc_out<bool> hit;
    sc_out<sc_uint<cache_line_width>> data_out;

    bool valid;
    uint32_t tag;
    uint32_t data;

    // Process method
    void process() {
        if (!we) {
            if (valid && tag = tag_in.read()) {
                data_out,write(data)
                hit.write(true)
            }
        }
    }

    // Direct update from Cache Unit
    void update(uint32_t new_tag, uint32_t new_data) {
        valid = true;
        tag = new_tag;
        data = new_data;
    }

    // Constructor
    SC_CTOR(CACHE_LINE_FA) : valid(false), tag(-1), data(0) {
        SC_METHOD(process);
        sensitive << we << tag_in << data_in;
    }
};

#endif