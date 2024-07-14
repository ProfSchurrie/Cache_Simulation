#ifndef H_STORAGE_HPP
#define H_STORAGE_HPP

#include <systemc>
#include <unordered_map>
#include "systemc.h"
using namespace sc_core;

template <int dataWidth, int cacheline_width>
SC_MODULE(STORAGE) {
    sc_vector<sc_in<sc_dt::sc_uint<dataWidth>>> data;
    sc_in<unsigned int> address_in;
    sc_in<bool> we;

    sc_vector<sc_out<sc_dt::sc_uint<dataWidth>>> result;

    std::unordered_map<int, sc_dt::sc_uint<dataWidth>> storage;

    SC_CTOR(STORAGE) : data("data", cacheline_width / 4), result("result", cacheline_width / 4) {
        SC_THREAD(update);
        sensitive << we << address_in;
    }

    void update() {
        while (true) {
            wait();
            int address = address_in.read() & 0xfffffffc;
            std::cout << "Storage: " << address << std::endl;

            if (we) {
                for (int i = 0; i < cacheline_width / 4; i++) {
                    storage[address + i] = data[i].read();
                }
            } else {
                if (storage.find(address + cacheline_width / 4) == storage.end()) {
                    // Alternatively set result to a default value - e.g. -1
                    // throw std::invalid_argument("Accessing unwritten address.");
                    for (int i = 0; i < cacheline_width / 4; i++) {
                        result[i].write(0x0);
                    }
                    return;
                }
                for (int i = 0; i < cacheline_width / 4; i++) {
                    result[i].write(storage[address + i]);
                }
            }
        }
    }
};

#endif
