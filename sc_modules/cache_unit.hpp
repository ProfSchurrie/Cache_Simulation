#ifndef CACHE_UNIT_HPP
#define CACHE_UNIT_HPP

#include <systemc.h>
#include <unordered_map>

SC_MODULE(cache_unit) {
    // Input signals
    sc_in<sc_uint<1>> we;
    sc_in<sc_uint<32>> addr;
    sc_in<sc_uint<32>> data;
    
    // Output signal
    sc_out<sc_uint<32>> read_out;

    // Cache storage
    std::unordered_map<uint32_t, uint32_t> cache;

    // Process method
    void process() {
        if (we.read() == 1) {
            // Write to cache
            cache[addr.read()] = data.read();
        } else {
            // Read from cache
            auto it = cache.find(addr.read());
            if (it != cache.end()) {
                read_out.write(it->second);
            } else {
                read_out.write(0);  // Default value if address not found
            }
        }
    }

    // Constructor
    SC_CTOR(cache_unit) {
        SC_METHOD(process);
        sensitive << we << addr << data;
    }
};

#endif // CACHE_UNIT_HPP