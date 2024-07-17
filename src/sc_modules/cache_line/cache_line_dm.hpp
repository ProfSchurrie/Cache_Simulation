#ifndef CACHE_LINE_DM_HPP
#define CACHE_LINE_DM_HPP

#include <systemc.h>
using namespace sc_core;

// cache_line_width in bits
SC_MODULE(CACHE_LINE_DM) {

    // Input
    sc_in<unsigned int> tag_in;

    // Output
    sc_out<bool> hit;
    // sc_out<bool> valid; valid flag out-of-scope for task
    sc_vector<sc_out<sc_dt::sc_uint<32>>> data_out;
    sc_out<uint32_t> tag_out;

    // bool valid;
    int cache_line_width;
    uint32_t tag;
    uint32_t* data;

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
        for(int i = 0; i < cache_line_width/4; i++){
            std::cout << std::hex << new_data[i] << " ";
        }
        std::cout << std::endl;
        tag = new_tag;
        for (int i = 0; i < data_out.size(); i++) {
            data[i] = new_data[i];
        }
    }

    ~CACHE_LINE_DM() {
        std::cout << "delete cache line" << std::endl;
        delete data;
    }

    //void set_valid(bool v) { valid = v; }

    SC_HAS_PROCESS(CACHE_LINE_DM);

    CACHE_LINE_DM(sc_module_name name, int cache_line_width) :
        sc_module(name), cache_line_width(cache_line_width), tag(-1), data{}, data_out("data_out", cache_line_width / 4) {
        data = (uint32_t*)malloc(sizeof(uint32_t) * cache_line_width / 4);
        for(int i = 0;i < cache_line_width/ 4;i++){
            data[i] = 0;
            data_out[i].initialize(0);
        }

        SC_METHOD(process);
        sensitive << tag_in;
    }
};

#endif
