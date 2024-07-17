#ifndef CACHE_LINE_DM_HPP
#define CACHE_LINE_DM_HPP

#include <systemc.h>
using namespace sc_core;

// cache_line_width in bits
template <int cache_line_width>
SC_MODULE(CACHE_LINE_DM) {

    // Input
    sc_in<unsigned int> tag_in;

    // Output
    sc_out<bool> hit;
    // sc_out<bool> valid; valid flag out-of-scope for task
    sc_vector<sc_out<sc_dt::sc_uint<32>>> data_out;
    sc_out<uint32_t> tag_out;

    // bool valid;
    uint32_t tag;
    uint32_t data[cache_line_width / 4];

    // Process method
    void process() {
        std::cout << "recieved tag: " << std::hex << tag_in.read() << std::endl;
        if (tag == tag_in.read()) {
            for (int i = 0; i < data_out.size(); i++) {
                data_out[i].write(data[i]);
            }
            hit.write(true);
        } else{
            hit.write(false);
        }
        tag_out.write(tag);
    }

    // Direct update from Cache Unit
    void update(uint32_t new_tag, uint32_t new_data[]) {
        std::cout << "writing tag: " << std::hex << new_tag << std::endl;
        std::cout << "line:" << std::endl;
        for(int i = 0; i < sizeof(new_data); i++){
            std::cout << std::hex << new_data[i] << " ";
        }
        std::cout << std::endl;
        valid = true;
        tag = new_tag;
        for (int i = 0; i < data_out.size(); i++) {
            data[i] = new_data[i];
        }
    }

    //void set_valid(bool v) { valid = v; }

    SC_HAS_PROCESS(CACHE_LINE_DM);

    CACHE_LINE_DM(sc_module_name name) :
        sc_module(name), tag(-1), data{}, data_out("data_out", cache_line_width / 4) {

        SC_METHOD(process);
        sensitive << tag_in;
    }
};

#endif
