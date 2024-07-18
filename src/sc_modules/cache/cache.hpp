#ifndef CACHE_HPP
#define CACHE_HPP

#include <systemc.h>
#include "../cache_line/cache_line_dm.hpp"
using namespace sc_core;

// cache_line_width in bits
/**
 * Cache module implementation: Helper module of cache unit to initialize and manage the cache lines
 *
 * Variables:
 * cache_line_width: int - Size of cache line in byte
 * num_cache_lines: int - Number of cache lines in cache
 * seq: unsigned int - Sequence number
 * cache_lines: CACHE_LINE** - Cache line module instances of this cache
 *
 * Signals in:
 * tag: unsigned int - Tag for read/write by cache unit
 * index_in: int - Index of the cache line for read/write by cache unit
 * trigger_in: unsigned int - Secondary signal to trigger process() method when input signals stay unchanged
 * ri: bool - Resolve index flag indicating if index_in or the index derived from tag should be used
 * hit: vector of bool - Hits of the cache lines
 * tag_in: vector of unsigned int - Tags of the cache lines
 * data_out: vector of vector of sc_unit<32> - Data vectors of cache lines as 32bit blocks, size is cache line size / 4
 *
 * Signals out:
 * hit_out: bool - Forwarding of hit signal of selected cache line
 * my_data_out: vector of sc_uint<32> - Forwarding of data_out data of selected cache line
 * index_out: int - Index of selected cache line
 * trigger: vector of unsigned int - Secondary signal to trigger process() method of cache lines when input signals stay unchanged
 * tag_out: vector of uint_32_t - Forwarding of tag signal of selected cache line
 */
SC_MODULE(CACHE) {
    /// Input
    sc_in<unsigned int> tag;
    sc_in<int> index_in;
    sc_in<unsigned int> trigger_in;
    sc_in<bool> ri;
    sc_vector<sc_signal<bool>> hit;
    sc_vector<sc_signal<unsigned int>> tag_in;
    sc_vector<sc_vector<sc_signal<sc_dt::sc_uint<32>>>> data_out;

    /// Output
    sc_out<bool> hit_out;
    sc_vector<sc_out<sc_dt::sc_uint<32>>> my_data_out;
    sc_out<int> index_out;
    sc_vector<sc_signal<unsigned int>> trigger;
    sc_vector<sc_signal<uint32_t>> tag_out;

    int cache_line_width;
    int num_cache_lines;
    unsigned int seq;

    CACHE_LINE_DM** cache_lines;

    /**
     * SystemC process method
     * Reads the data of a requested cache line to the cache unit. Resolves the index for a given tag if necessary.
     */
    void process() {
        while (true) {
            wait();
            seq++;
            if(ri){
                for(int i = 0;i < num_cache_lines;i++){
                    trigger[i].write(seq);
                    tag_in[i].write(tag.read());
                }
                wait(1,SC_NS);
                hit_out.write(false);
                for(int i = 0;i < num_cache_lines;i++){
                    if(hit[i].read()){
                        index_out.write(i);
                        hit_out.write(true);
                        break;
                    }
                }
            }
            else{
                int index = index_in.read();
                trigger[index].write(seq);
                tag_in[index].write(tag.read());
                wait(1,SC_NS);
                bool c_hit = hit[index].read();
                hit_out.write(hit[index].read());
                for (int i = 0; i < cache_line_width / 4; i++) {
                    my_data_out[i].write(data_out[index][i].read());
                }
            }
        }
    }

    /**
     * Update method to directly update a cache line
     * @param new_tag: uint32_t - Tag assigned to the cache line
     * @param new_data: uint32_t* - Data assigned to the cache line
     * @param index: int - Index of selected cache line
     */
    void update(uint32_t new_tag, uint32_t new_data[], int index) {
        cache_lines[index]->update(new_tag, new_data);
    }

    /// Cache destructor
    ~CACHE() {
        for (int i = 0; i < num_cache_lines; ++i) {
            delete cache_lines[i];
        }
        delete[] cache_lines;
    }

    /// SC_HAS_PROCESS declaration
    SC_HAS_PROCESS(CACHE);

    /**
     * Cache constructor
     * @param name: sc_module_name - Name of module instance
     * @param cache_line_width: int - Size of cache line in byte
     * @param num_cache_lines: int - Amount of cache lines
     * Initializes the needed vectors and the cache lines used by the module
     * Assignment of process() as SC_METHOD
     * Sensitivity for tag_in, tigger signals
     */
    CACHE(sc_module_name name, int cache_line_width, int num_cache_lines)
        : cache_line_width(cache_line_width), num_cache_lines(num_cache_lines), seq(5) {

        /// Initialize vectors
        tag_in.init(num_cache_lines);
        hit.init(num_cache_lines);
        data_out.init(num_cache_lines);
        trigger.init(num_cache_lines);
        my_data_out.init(cache_line_width / 4);  // Initialize my_data_out

        for (int i = 0; i < num_cache_lines; ++i) {
            data_out[i].init(cache_line_width / 4);
        }
        tag_out.init(num_cache_lines);

        /// Initialize cache lines
        cache_lines = new CACHE_LINE_DM*[num_cache_lines];

        for (int i = 0; i < num_cache_lines; ++i) {
            cache_lines[i] = new CACHE_LINE_DM(sc_gen_unique_name("cache_line"), cache_line_width);
            cache_lines[i]->tag_in(tag_in[i]);
            cache_lines[i]->hit(hit[i]);
            cache_lines[i]->trigger(trigger[i]);
            for (int j = 0; j < cache_line_width / 4; ++j) {
                cache_lines[i]->data_out[j](data_out[i][j]);
            }
            cache_lines[i]->tag_out(tag_out[i]);
        }

        SC_THREAD(process);
        sensitive << index_in << tag << trigger_in;
    }
};

#endif