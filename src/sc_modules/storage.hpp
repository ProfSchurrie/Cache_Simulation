#ifndef H_STORAGE_HPP
#define H_STORAGE_HPP

#include <systemc>
#include <unordered_map>
#include "systemc.h"
using namespace sc_core;

/**
 * Storage module implementation: Abstraction of a real-world storage architecture
 *
 * Templates:
 * dataWidth: int - Width of singular storage block -> DEFAULT: 32bit
 *
 * Variables:
 * cacheline_size: int - Size of cache line in byte
 * storage: std::unordered_map<int, sc_dt::sc_uint<dataWidth>> - Map<Address, Data> abstracting a storage implementation
 *
 * Signals in:
 * data: vector of sc_uint<dataWidth> - Data of a cache line to be placed into the storage
 * address_in: unsigned int - Memory address for requesting & storing data
 * we: bool - Write-enabled-flag to switch between read/write operations
 *
 * Signals out:
 * result: vector of sc_uint<dataWidth> - Requested data with the width of a cache line
 */
template <int dataWidth>
SC_MODULE(STORAGE) {
    /// Input
    sc_vector<sc_in<sc_dt::sc_uint<dataWidth>>> data;
    sc_in<unsigned int> address_in;
    sc_in<bool> we;

    ///Output
    sc_vector<sc_out<sc_dt::sc_uint<dataWidth>>> result;

    std::unordered_map<int, sc_dt::sc_uint<dataWidth>> storage;
    int cacheline_size;


    /// SC_HAS_PROCESS declaration
    SC_HAS_PROCESS(STORAGE);

    /**
     * Storage constructor
     * @param name: sc_module_name - Name of module instance
     * @param cache_line_width: int - Size of cache line in byte
     * Assignment of process() as SC_METHOD
     * Sensitivity for we, address_in, data signals
     */
    STORAGE(sc_module_name name, int cache_line_width) : cacheline_size(cache_line_width), data("data", cache_line_width / 4), result("result", cache_line_width / 4) {
        SC_METHOD(process);
        sensitive << we << address_in;
        for (auto& d : data) {
            sensitive << d;
        }
    }

    /**
     * SystemC process method
     * Processes inbound signals to write data to storage or return data to outbound signals
     * Lazy initialization of previously unused storage cells with default value 0
     */
    void process() {
        int offsetBits = log2(cacheline_size/4);
        unsigned int mask = ~((1 << offsetBits) - 1);
        int address = address_in.read() & mask;
        std::cout << "recieved we: " << we.read() << " addr: " << std::hex << address << std::endl;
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
