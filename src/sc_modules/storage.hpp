#ifndef H_STORAGE_HPP
#define H_STORAGE_HPP

#include <systemc>
#include "systemc.h"
#include <unordered_map>
using namespace sc_core;

template <int dataWidth, int cacheline_width>
SC_MODULE(STORAGE)
{
    sc_vector<sc_in<sc_uint<dataWidth>>> data;
    sc_in<int> address_in;
    sc_in<bool> we;

    sc_vector<sc_out<sc_uint<dataWidth>>> result;

    std::unordered_map<int, sc_uint<dataWidth>> storage;

    SC_CTOR(STORAGE) : data("data", cacheline_width / 4), result("result", cacheline_width / 4)
    {
        SC_THREAD(update);
        sensitive << we << data << address_in;
    }

    void update()
    {
        int address = address_in.read()&0xfffffffc;

        while (true)
        {
            if (we)
            {
                for(int i = 0;i < cacheline_width/4; i++){
                    storage[address+i] = data[i].read();
                }
            }
            else
            {
                if (storage.find(address + cacheline_width/4) == storage.end())
                {
                    // Alternatively set result to a default value - e.g. -1
                    throw std::invalid_argument("Accessing unwritten address.");
                }
                for(int i = 0;i < cacheline_width/4; i++){
                    result[i].write(storage[address+i]);
                }
            }

            wait();
        }
    }
};

#endif
