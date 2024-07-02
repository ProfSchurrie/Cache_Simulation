#ifndef CACHE_LINE_DM_HPP
#define CACHE_LINE_DM_HPP

#include <systemc.h>
using namespace sc_core;

//cache_line_width in bits
template<int cache_line_width>
SC_MODULE(CACHE_LINE_DM) {

    // Input
    sc_in<bool> we;
    sc_in<int> tag_in;
    sc_in<sc_uint<cache_line_width>> data_in;
    
    // Output
    sc_out<bool> hit;
    sc_out<sc_uint<cache_line_width>> data_out;

    bool valid;
    uint32_t tag;
    uint32_t data[cache_line_width / 4];

    // Process method
    void process() {
        if (we) {
            tag = tag_in.read();
            data = data_in.read();
            valid = true;
        } else {
            if (valid && tag == tag_in.read()) {
                data_out.write(data);
                hit.write(true)
            }
        }
    }

    // Direct update from Cache Unit
    void update(uint32_t new_tag, uint32_t new_data[]) {
        valid = true;
        tag = new_tag;
        data = new_data;
    }

    // Constructor
    SC_CTOR(CACHE_LINE_DM) : valid(false), tag(-1), data({}) {
        SC_METHOD(process);
        sensitive << we << tag_in <<data_in;
    }
};

#endif