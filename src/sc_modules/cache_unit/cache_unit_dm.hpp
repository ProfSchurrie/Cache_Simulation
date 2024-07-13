#ifndef CACHE_UNIT_DM_HPP
#define CACHE_UNIT_DM_HPP

#include <string>
#include "sc_modules/cache_reader/cache_reader_dm.hpp"
#include "sc_modules/cache_reader/cache_reader_output.hpp"
#include "sc_modules/cache_line/cache_line_dm.hpp"
#include "sc_modules/storage.hpp"
#include "sc_modules/addr_splitter.hpp"
#include <systemc.h>
using namespace sc_core;

template <int cacheline_size>
struct Cache_Unit_DM : public sc_module {
    int cacheline_amount;
    unsigned memorylatacy;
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

    // Output signal
    sc_out<sc_uint<32>> data_out;

    // Signals
    sc_signal<sc_uint<cacheline_size_in_bits>> line_to_write;
    sc_signal<bool> write_line;


    Cache_Unit_DM(sc_module_name name, int cacheline_amount, unsigned memorylatacy) : sc_module(name) 
    : sc_module(name), cacheline_amount(cacheline_amount), memory_latency(memory_latency){
        cacheline_amount = cacheline_amount;
        memorylatacy = memorylatacy;

        cache_lines = new CACHE_LINE_DM<cacheline_size>*[cacheline_amount]; 
        for (int i = 0; i < cacheline_amount; ++i) {
            cache_lines[i] = new CACHE_LINE_DM<int>("cacheline " + std::to_string(i));
        }
        reader_input = new cache_reader("reader_input", cacheline_size/8, cacheline_amount);
        reader_output = new cache_read_out<cacheline_size>("reader_output", cacheline_size/8, cacheline_amount);
        output = new output<cacheline_size>("output", cacheline_size/8, cacheline_amount, memorylatacy);
        storage = new STORAGE<32>("storage");
        addr_splitter = new ADD("tag_multiplexer", cacheline_amount);
        
        sc_vector<sc_signal<int>> tags_out_ri("tags out reader input", cacheline_amount);
        sc_vector<sc_signal<int>> tags_out_mp("tags out tag_multiplexer", cacheline_amount);
        sc_vector<sc_signal<bool>> cache_hits("cache_hits", cacheline_amount);
        sc_vector<sc_signal<sc_uint<cacheline_size>>> cacheline_data_out("cacheline_data_out", cacheline_amount);
        sc_signal<sc_uint<cacheline_size_in_bits>> cacheline;
        sc_signal<bool> cache_hit_read_out;
        sc_signal<sc_bv<dataWidth>> memline;
        sc_signal<sc_uint<32>> result;
        sc_signal<sc_uint<32>> read_addr;
        sc_signal<sc_uint<32>> multi_addr;



        reader_input->we_in(we_in);
        reader_input->addr_in(addr_in);

        for (int i = 0; i < tags_out_ri.size(); ++i) {
            reader_input->read_out[i](tags_out_ri[i]);
        }

        for (int i = 0; i < tags_out_ri.size(); ++i) {
            tag_multiplexer->tag_in_read[i](tags_out_ri[i]);
        }

        for (int i = 0; i < tags_out_mp.size(); ++i) {
            tag_multiplexer->tag_out[i](tags_out_mp[i]);
        }

        for (int i = 0; i < cacheline_amount; ++i) {
            cache_lines[i]->we(we_in);
            cache_lines[i]->tag_in(tags_out_mp[i]);
            cache_lines[i]->hit(cache_hits[i]);
            cache_lines[i]->data_out(cacheline_data_out[i]);
        }

        reader_output->addr_in(addr_in);

        for (int i = 0; i < cacheline_data_out.size(); ++i) {
            reader_output->read_in[i](cacheline_data_out[i]);
            reader_output->cache_hits[i](cache_hits[i]);
        }

        reader_output->cacheline(cacheline);
        reader_output->cache_hit_out(cache_hit_read_out);
        reader_output->addr_out(read_addr);

        addr_multiplexer->addr_in_read(read_addr);
        addr_multiplexer->we(we_in);
        addr_multiplexer->addr_out(multi_addr);

        storage->we(we_in);
        storage->address(multi_addr);
        storage->result(memline);
        
        output->cache_hit(cache_hit_read_out);
        output->cacheline(cacheline);
        output->addr_in(addr_in);
        output->memline(memline);
        output->data(result);
        output->write_line(line_to_write);
        output->cache_hit_out(write_line);
        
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

        if (we_in.read()) {
            //WRITER
            //Select cache_line & get data
            CACHE_LINE_DM current_line = cache_lines[index];
            sc_vector<sc_out<sc_uint<32>>> line_vector = current_line.data_out;
            line_vector[offset] = data_in.read();
            current_line.update(tag, line_vector);

            wait(SC_ZERO_TIME);

            //Write-through to storage
            storage.data = data_in.read();
            storage.address = addr_in.read();
            storage.we = true;

            wait(SC_ZERO_TIME);

        } else {
            //READER
        }
    }

    SC_HAS_PROCESS(Cache_Unit_DM)
};
#endif // CACHE_UNIT_HPP