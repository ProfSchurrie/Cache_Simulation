#ifndef CACHE_LINE_DM_HPP
#define CACHE_LINE_DM_HPP

#include <systemc.h>
using namespace sc_core;

//cache_line_width in bits
template<int cache_line_width>
SC_MODULE(CACHE_LINE_DM) {

    // Input
    sc_in<int> tag_in;
    // sc_in<sc_uint<cache_line_width>> data_in;
    
    // Output
    sc_out<bool> hit;
    sc_vector<sc_out<sc_uint<32>>> data_out;
    sc_out<uint32_t> tag_out;

    bool valid;
    uint32_t tag;
    uint32_t data[cache_line_width / 4];

    // Process method
    void process() {
        if (valid && tag == tag_in.read()) {
            for(int i = 0; i < data_out.size(); i++){
                data_out[i].write(data[i]);
            }
            hit.write(true);
        }
        tag_out.write(tag);
    }

    // Direct update from Cache Unit
    void update(uint32_t new_tag, uint32_t new_data[]) {
        valid = true;
        tag = new_tag;
        for(int i = 0; i < data_out.size(); i++){
            data_out[i].write(new_data[i]);
        }
    }

    void set_valid(bool valid){
        this.valid = valid;
    }

    SC_HAS_PROCESS(CACHE_LINE_DM);

    // Constructor
    //SC_CTOR(CACHE_LINE_DM) : valid(false), tag(-1), data({}), data_out("data_out", cache_line_width / 4) {
    //    SC_METHOD(process);
    //    sensitive << tag_in;
    //}
    CACHE_LINE_DM(sc_module_name name) : sc_module(name), valid(false), tag(-1), data({}), data_out("data_out", cache_line_width / 4)
    {
        SC_METHOD(process);
        sensitive << tag_in;
    }
};

#endif