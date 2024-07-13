#ifndef CACHE_UNIT_HPP
#define CACHE_UNIT_HPP

#include <string>
#include "../cache_line/cache_line_dm.hpp"
#include "../storage.hpp"
#include <systemc.h>
using namespace sc_core;

template <int cacheline_size>
struct Cache_Unit: public sc_module {
    int cacheline_amount;
    unsigned memorylatency;
    unsigned cachelatency;
    int offset_bits;
    int index_bits;

    // Moduls
    CACHE_LINE_DM<cacheline_size>** cache_lines;
    STORAGE<32, cacheline_size>* storage;

    // Input signals
    sc_in<bool> we_in;
    sc_in<sc_uint<32>> addr_in;
    sc_in<sc_uint<32>> data_in;
    sc_vector<sc_in<bool>> cache_hits;
    sc_vector<sc_in<uint32_t>> tags_in;
    sc_vector<sc_in<sc_uint<32>>> memline_in;

    // Output signal
    sc_out<sc_uint<32>> data_out;
    sc_vector<sc_out<int>> read_out;
    sc_out<int> addr_out;
    sc_out<bool> we_out;
    sc_vector<sc_out<sc_uint<32>>> memline_out;


    Cache_Unit(sc_module_name name, int cacheline_amount, unsigned memorylatency,
     unsigned cachelatency, int offset_bits, int index_bits)
    : sc_module(name), cacheline_amount(cacheline_amount), memorylatency(memorylatency),
     cachelatency(cachelatency), offset_bits(offset_bits), index_bits(index_bits),
     cache_hits("cache_hits", cacheline_amount), tags_in("tags_in", cacheline_amount), 
     memline_in("memline_in", cacheline_size/4), read_out("read_out", cacheline_amount),
     memline_out("memline_out", cacheline_size/4), cache_lines(nullptr), 
     storage(nullptr)
    {

        cache_lines = new CACHE_LINE_DM<cacheline_size>*[cacheline_amount]; 
        for (int i = 0; i < cacheline_amount; ++i) {
            std::string line_name = "cacheline " + std::to_string(i);
            cache_lines[i] = new CACHE_LINE_DM<cacheline_size>(sc_gen_unique_name(line_name.c_str()));
            cache_lines[i]->tag_in(read_out[i]);
            cache_hits[i](cache_lines[i]->hit);
            tags_in[i](cache_lines[i]->tag_out);
        }
        storage = new STORAGE<32, cacheline_size>("storage");
        storage->address_in(addr_out);
        storage->we(we_out);
        for(int i = 0;i < memline_out.size(); i++){
            storage->data[i](memline_out[i]);
            memline_in[i](storage->result[i]);
        }


        
        SC_METHOD(process);
        sensitive << we_in << addr_in << data_in;
        cout << "Test2";
    }

    ~Cache_Unit() {
        for (int i = 0; i < cacheline_amount; ++i) {
            delete cache_lines[i];
        }
        delete[] cache_lines;
        delete storage;
    }

    void process() {
        //Calculate tag, index & offset
        int tag = addr_in.read().range(31, offset_bits + index_bits);
        int index = addr_in.read().range(offset_bits + index_bits - 1, offset_bits);
        int offset = addr_in.read().range(offset_bits - 1, 0);

        for (unsigned i = 0; i < read_out.size(); ++i) {
            read_out[i].write(0);
        }
        
        if (index < read_out.size()) {
            read_out[index].write(tag);
        }

        wait(SC_ZERO_TIME);

        CACHE_LINE_DM<cacheline_size>* current_line = cache_lines[index];
        sc_vector<sc_uint<32>> cacheline = current_line->data_out;
        bool cache_hit = cache_hits[index];

        if (we_in.read()) {
            //WRITER
            //Select cache_line & get data

            sc_uint<32> line_vector[cacheline_size/4];

            for(int i = 0;i < cacheline.size(); i++){
                line_vector[i] = cacheline[i];
            }

            if(cache_hit){
                line_vector[offset] = data_in.read();
                current_line->update(tag, line_vector);
                wait(SC_ZERO_TIME);
                for(int i = 0;i < sizeof(line_vector); i++){
                    memline_out[i].write(line_vector[i]);
                }
                addr_out.write(addr_in.read());
                we_out.write(1);
            }
            else{
                addr_out.write(addr_in.read());
                we_out.write(0);
                wait(SC_ZERO_TIME);
                sc_uint<32> new_line[cacheline_size/4];
                for(int i = 0;i < memline_in.size(); i++) {
                    new_line[i] = memline_in[i].read();
                }
                new_line[offset] = data_in.read();
                for(int i = 0;i < sizeof(line_vector); i++){
                    memline_out[i].write(line_vector[i]);
                }

                int old_tag = tags_in[index].read();
                addr_out.write((old_tag<<offset_bits));
                we_out.write(1);
                current_line->update(tag, new_line);
            }

            line_vector[offset] = data_in.read();
            current_line->update(tag, line_vector);

        } else {
            if(!cache_hit){
                addr_out.write(addr_in.read());
                we_out.write(0);
                wait(SC_ZERO_TIME);
                data_out.write(memline_in[offset].read());
                sc_uint<32> write_line[cacheline_size/4];
                for(int i = 0;i < sizeof(write_line); i++){
                    write_line[i] = memline_in[i].read();
                }
                cache_lines[index]->update(tag, write_line);
            } else{
                data_out.write(cacheline[offset]);
            }
        }
    }

    SC_HAS_PROCESS(Cache_Unit);
};
#endif // CACHE_UNIT_HPP