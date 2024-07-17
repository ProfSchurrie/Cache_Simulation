#ifndef H_STORAGE_HPP
#define H_STORAGE_HPP

#include <systemc>
#include <unordered_map>
#include "systemc.h"
using namespace sc_core;

template <int dataWidth>
SC_MODULE(STORAGE) {
    int cacheline_size;

    sc_vector<sc_in<sc_dt::sc_uint<dataWidth>>> data;
    sc_in<unsigned int> address_in;
    sc_in<bool> we;

    sc_vector<sc_out<sc_dt::sc_uint<dataWidth>>> result;

    std::unordered_map<int, sc_dt::sc_uint<dataWidth>> storage;

    SC_CTOR(STORAGE) : data("data", cacheline_width / 4), result("result", cacheline_width / 4) {
        SC_METHOD(update);
        sensitive << we << address_in;
    }

    Cache_Unit(sc_module_name name, int cacheline_size) :
        sc_module(name), cacheline_size(cacheline_size) {

        SC_THREAD(update);
        sensitive << data << address_in << we;
    }

    void update() {
        int offsetBits = log2(cacheline_size/4);
        unsigned int mask = ~((1 << offsetBits) - 1);
        int address = address_in.read() & mask;
        std::cout << "recieved we: " << we.read() << "addr: " << std::hex << address << std::endl;
        std::cout << "line:" << std::endl;
        for(int i = 0; i < data.size(); i++){
            std::cout << std::hex << data[i].read() << " ";
        }
        std::cout << std::endl;

        if (we) {
            for (int i = 0; i < cacheline_size / 4; i++) {
                storage[address + i] = data[i].read();
            }
        } else {
            if (storage.find(address) == storage.end()) {
                // Alternatively set result to a default value - e.g. -1
                // throw std::invalid_argument("Accessing unwritten address.");
                for (int i = 0; i < cacheline_size / 4; i++) {
                    result[i].write(0x0);
                }
                return;
            }
            for (int i = 0; i < cacheline_size / 4; i++) {
                result[i].write(storage[address + i]);
            }
        }
    }
};

#endif
