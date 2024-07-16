#ifndef CACHE_UNIT_HPP
#define CACHE_UNIT_HPP

#include <string>
#include <systemc.h>
#include "../cache_line/cache_line_dm.hpp"
#include "../storage.hpp"
using namespace sc_core;

template <int cacheline_size>
struct Cache_Unit : public sc_module {
    int cacheline_amount;
    unsigned memorylatency;
    unsigned cachelatency;
    int offset_bits;
    int index_bits;
    bool isDirectMapped;

    // Modules
    CACHE_LINE_DM<cacheline_size> **cache_lines;
    STORAGE<32, cacheline_size> *storage;

    // Input signals
    sc_in<bool> we_in;
    sc_in<sc_dt::sc_uint<32>> addr_in;
    sc_in<sc_dt::sc_uint<32>> data_in;
    sc_vector<sc_signal<bool>> cache_hits;
    sc_vector<sc_signal<uint32_t>> tags_in;
    sc_vector<sc_signal<sc_dt::sc_uint<32>>> memline_in;

    // Output signals
    sc_out<sc_dt::sc_uint<32>> data_out;
    sc_vector<sc_signal<int>> read_out;
    sc_signal<unsigned int> addr_out;
    sc_signal<bool> we_out;
    sc_vector<sc_signal<sc_dt::sc_uint<32>>> memline_out;
    sc_vector<sc_vector<sc_signal<sc_dt::sc_uint<32>>>> cache_data_out;

    Cache_Unit(sc_module_name name, int cacheline_amount, unsigned memorylatency, unsigned cachelatency,
               int offset_bits, int index_bits, bool isDirectMapped) :
        sc_module(name), cacheline_amount(cacheline_amount), memorylatency(memorylatency), cachelatency(cachelatency),
        offset_bits(offset_bits), index_bits(index_bits), cache_hits("cache_hits", cacheline_amount),
        tags_in("tags_in", cacheline_amount), memline_in("memline_in", cacheline_size / 4),
        read_out("read_out", cacheline_amount), memline_out("memline_out", cacheline_size / 4), cache_lines(nullptr),
        storage(nullptr), cache_data_out("cache_data_out", cacheline_amount), isDirectMapped(isDirectMapped) {
        for (int i = 0; i < cacheline_amount; ++i) {
            cache_data_out[i].init(cacheline_size / 4);
        }

        cache_lines = new CACHE_LINE_DM<cacheline_size> *[cacheline_amount];
        for (int i = 0; i < cacheline_amount; ++i) {
            std::string line_name = "cacheline_" + std::to_string(i);
            cache_lines[i] = new CACHE_LINE_DM<cacheline_size>(sc_gen_unique_name(line_name.c_str()));
            cache_lines[i]->tag_in(tags_in[i]);
            cache_lines[i]->hit(cache_hits[i]);
            cache_lines[i]->tag_out(tags_in[i]);

            for (int j = 0; j < cacheline_size / 4; ++j) {
                cache_lines[i]->data_out[j](cache_data_out[i][j]);
            }

            std::cout << "Debug: Bound cache line " << i << std::endl;
        }

        storage = new STORAGE<32, cacheline_size>("storage");
        storage->address_in(addr_out);
        storage->we(we_out);
        for (int i = 0; i < storage->result.size(); i++) {
            storage->data[i](memline_out[i]);
            storage->result[i](memline_in[i]);
        }

        SC_THREAD(process);
        sensitive << we_in << addr_in << data_in;
    }

    ~Cache_Unit() {
        for (int i = 0; i < cacheline_amount; ++i) {
            delete cache_lines[i];
        }
        delete[] cache_lines;
        delete storage;
    }

    void process() {
        while (true) {
            wait();
            // Index bits only respected when direct mapped
            if (isDirectMapped) {
                int tag = addr_in.read().range(31, offset_bits + index_bits);

            } else {
                int tag = addr_in.read().range(31, offset_bits);
            }
            int index = addr_in.read().range(offset_bits + index_bits - 1, offset_bits);
            int offset = addr_in.read().range(offset_bits - 1, 0);

            for (unsigned i = 0; i < read_out.size(); ++i) {
                read_out[i].write(0);
            }

            if (index < read_out.size()) {
                read_out[index].write(tag);
            }

            wait(SC_ZERO_TIME);

            CACHE_LINE_DM<cacheline_size> *current_line = cache_lines[index];
            uint32_t line_vector[cacheline_size / 4];
            for (int i = 0; i < cacheline_size / 4; i++) {
                line_vector[i] = cache_data_out[index][i].read();
            }
            bool cache_hit = cache_hits[index];

            if (we_in.read()) {
                if (cache_hit) {
                    line_vector[offset] = data_in.read();
                    current_line->update(tag, line_vector);
                    wait(SC_ZERO_TIME);
                    for (int i = 0; i < cacheline_size / 4; i++) {
                        memline_out[i].write(line_vector[i]);
                    }
                    addr_out.write(addr_in.read());
                    we_out.write(1);
                    wait(SC_ZERO_TIME);
                } else {
                    addr_out.write(addr_in.read());
                    we_out.write(0);
                    wait(SC_ZERO_TIME);
                    uint32_t new_line[cacheline_size / 4];
                    for (int i = 0; i < cacheline_size / 4; i++) {
                        new_line[i] = memline_in[i].read();
                    }
                    new_line[offset] = data_in.read();
                    for (int i = 0; i < cacheline_size / 4; i++) {
                        memline_out[i].write(line_vector[i]);
                    }

                    int old_tag = tags_in[index].read();
                    addr_out.write((old_tag << offset_bits));
                    we_out.write(1);
                    wait(SC_ZERO_TIME);
                    current_line->update(tag, new_line);
                }

                line_vector[offset] = data_in.read();
                current_line->update(tag, line_vector);
            } else {
                if (!cache_hit) {
                    addr_out.write(addr_in.read());
                    we_out.write(0);
                    wait(SC_ZERO_TIME);
                    data_out.write(memline_in[offset].read());
                    uint32_t write_line[cacheline_size / 4];
                    for (int i = 0; i < cacheline_size / 4; i++) {
                        write_line[i] = memline_in[i].read();
                    }
                    cache_lines[index]->update(tag, write_line);
                } else {
                    data_out.write(line_vector[offset]);
                }
            }
        }
    }

    SC_HAS_PROCESS(Cache_Unit);
};

#endif // CACHE_UNIT_HPP
