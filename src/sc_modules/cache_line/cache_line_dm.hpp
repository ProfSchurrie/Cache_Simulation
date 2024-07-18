#ifndef CACHE_LINE_DM_HPP
#define CACHE_LINE_DM_HPP

#include <systemc.h>
using namespace sc_core;

/**
 * Cache line module implementation: Singular cache line of the cache
 *
 * Variables:
 * cache_line_width: int - Size of cache line in byte
 * tag: uint32_t - Tag currently stored in the cache line
 * data: uint32_t* - Array with currently stored 32bit data blocks, size is cache (line size / 4)
 *
 * Signals in:
 * tag_in: unsigned int - Tag currently searched for
 * trigger: unsigned int - Secondary signal to trigger process() method when input signals stay unchanged
 *
 * Signals out:
 * hit: bool - Indicates if a hit occured for the current tag_in
 * data_out: vector of sc_dt::sc_uint<32> - Vector with currently stored 32bit data blocks, size is cache line size / 4
 */
SC_MODULE(CACHE_LINE_DM) {
    /// Input
    sc_in<unsigned int> tag_in;
    sc_in<unsigned int> trigger;

    /// Output
    sc_out<bool> hit;
    sc_vector<sc_out<sc_dt::sc_uint<32>>> data_out;
    sc_out<uint32_t> tag_out;

    int cache_line_width;
    uint32_t tag;
    uint32_t* data;

    /**
     * SystemC process method
     * Reads tag_in and if matching with tag writes data to data_out and true to hit
     * Otherwise writes false to hit
     * Always writes tag to tag_out
     */
    void process() {
        std::cout << "received tag: " << std::hex << tag_in.read() << std::endl;
        if (tag == tag_in.read()) {
            for (int i = 0; i < data_out.size(); i++) {
                data_out[i].write(data[i]);
            }
            hit.write(true);
        } else {
            hit.write(false);
        }
        tag_out.write(tag);
    }

    /**
     * Update method to directly update a cache line from the cache unit
     * @param new_tag: uint32_t - Tag assigned to the cache line
     * @param new_data: uint32_t* - Data assigned to the cache line
     */
    void update(uint32_t new_tag, uint32_t new_data[]) {
        std::cout << "writing tag: " << std::hex << new_tag << std::endl;
        std::cout << "line:" << std::endl;
        for (int i = 0; i < cache_line_width / 4; i++) {
            std::cout << std::hex << new_data[i] << " ";
        }
        std::cout << std::endl;
        tag = new_tag;
        for (int i = 0; i < data_out.size(); i++) {
            data[i] = new_data[i];
        }
    }

    /// Cache line destructor
    ~CACHE_LINE_DM() {
        std::cout << "delete cache line" << std::endl;
        delete[] data;  // Correct memory cleanup
    }

    /// SC_HAS_PROCESS declaration
    SC_HAS_PROCESS(CACHE_LINE_DM);

    /**
     * Cache line constructor
     * @param name: sc_module_name - Name of module instance
     * @param cache_line_width: int - Size of cache line in byte
     * Assignment of process() as SC_METHOD
     * Sensitivity for tag_in, tigger signals
     */
    CACHE_LINE_DM(sc_module_name name, int cache_line_width)
        : sc_module(name), cache_line_width(cache_line_width), tag(-1), data{}, data_out("data_out", cache_line_width / 4) {
        data = new uint32_t[cache_line_width / 4];  // Correct memory allocation
        for (int i = 0; i < cache_line_width / 4; i++) {
            data[i] = 0;
            data_out[i].initialize(0);
        }

        SC_METHOD(process);
        sensitive << tag_in << trigger;
    }
};

#endif
