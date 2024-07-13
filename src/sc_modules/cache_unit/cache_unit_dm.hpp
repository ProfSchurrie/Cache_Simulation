#ifndef CACHE_UNIT_DM_HPP
#define CACHE_UNIT_DM_HPP

#include <string>
#include "sc_modules/cache_line/cache_line_dm.hpp"
#include "sc_modules/storage.hpp"
#include "sc_modules/addr_splitter.hpp"
#include <systemc.h>
using namespace sc_core;

template <int cacheline_size>
struct Cache_Unit_DM : public sc_module {
    int cacheline_amount;
    unsigned memorylatacy;
    unsigned cachelatacy;
    int offset_bits;
    int index_bits;

    // Moduls
    CACHE_LINE_DM<cacheline_size>** cache_lines = nullptr;
    cache_reader* reader_input = nullptr;
    cache_read_out* reader_output = nullptr;
    output* output = nullptr;
    STORAGE* storage = nullptr;
    ADDR_SPLITTER* addr_splitter = nullptr;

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
    sc_out<sc_uint<32>> addr_out;
    sc_out<sc_uint<1>> we_out;
    sc_vector<sc_out<sc_uint<32>>> memline_out;


    Cache_Unit_DM(sc_module_name name, int cacheline_amount, unsigned memorylatacy,
     unsigned cachelatacy, int offset_bits, int index_bits) : sc_module(name) 
    : sc_module(name), cacheline_amount(cacheline_amount), memory_latency(memory_latency),
     cachelatacy(cachelatacy), offset_bits(offset_bits), index_bits(index_bits),
     cache_hits("cache_hits", cacheline_amount), tags_in("tags_in", cacheline_amount), 
     memline_in("memline_in", cacheline_size/4), read_out("read_out", cacheline_amount),
     memline_out("memline_out", cacheline_size/4)
    {

        cache_lines = new CACHE_LINE_DM<cacheline_size>*[cacheline_amount]; 
        for (int i = 0; i < cacheline_amount; ++i) {
            cache_lines[i] = new CACHE_LINE_DM<int>("cacheline " + std::to_string(i));
        }
        storage = new STORAGE<32>("storage");
        addr_splitter = new ADD("addr_splitter", cacheline_amount);
        
        SC_METHOD(process);
        sensitive << we_in << addr_in << data_in;
        cout << "Test2";
    }

    void process() {
        //Calculate tag, index & offset
        addr_splitter.addr.write(addr_in.read());
        addr_splitter.index_length.write(index_bits);
        addr_splitter.offset_length.write(offset_bits);
        wait(SC_ZERO_TIME);

        int tag = addr_splitter.tag_bits.read();
        int index = addr_splitter.index_bits.read();
        int offset = addr_splitter.offset_bits.read();
        wait(SC_ZERO_TIME);

        we_out.write(0);

        for (unsigned i = 0; i < read_out.size(); ++i) {
            read_out[i].write(0);
        }
        
        if (index < read_out.size()) {
            read_out[index].write(tag);
        }

        wait(cachelatancy, SC_NS);

        CACHE_LINE_DM current_line = cache_lines[index];
        sc_vector<sc_uint<32>> cacheline = current_line.data_out;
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
                current_line.update(tag, line_vector);
                wait(SC_ZERO_TIME);
                for(int i = 0;i < line_vector.size(), i++){
                    memline_out[i].write(line_vector[i]);
                }
                addr_out.write(addr_in.read());
                we_out.write(1);
            }
            else{
                addr_out.write(addr_in.read());
                we_out.write(0);
                wait(memorylatancy, SC_NS);
                sc_uint<32> new_line[cacheline_size/4];
                for(int i = 0;i < memline_in.size(), i++){
                    new_line[i] = memline_in[i].read();
                }
                new_line[offset] = data_in.read();
                for(int i = 0;i < line_vector.size(), i++){
                    memline_out[i].write(line_vector[i]);
                }
                old_tag = tag_in.read();
                addr_out.write((old_tag<<offset_bits));
                offset_out.write(offset);
                we_out.write(1);
                current_line.update(tag, new_line);
            }

            line_vector[offset] = data_in.read();
            current_line.update(tag, line_vector);

        } else {
            if(!cache_hit){
                addr_out.write(addr_in.read());
                we_out.write(0);
                wait(memorylatancy, SC_NS);
                data_out.write(memline_in[offset].read());
                sc_uint<32> write_line[cacheline_size/4];
                for(int i = 0;i < write_line.size(), i++){
                    write_line[i] = memline_in[i].read();
                }
                cache_lines[index].update(tag, write_line);
            } else{
                data_out.write(cacheline[offset]);
            }
        }
    }

    SC_HAS_PROCESS(Cache_Unit_DM)
};
#endif // CACHE_UNIT_HPP