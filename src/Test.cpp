#include <systemc.h>
#include "sc_modules/cache/cache.hpp"
#include "sc_modules/cache_unit/cache_unit.hpp"
#include "project.hpp"
#include <iostream>
#include <vector>
#include <set>
#include <unordered_map>
#include <cstdlib>
#include <ctime>
#include <cmath>

SC_MODULE(TESTBENCH) {

    // Input
    sc_in<bool> start;

    int num_requests = 100000;  // Generate between 4 and 100 requests
    int cache_line_width = 8;
    int num_cachelines = 4;
    int isDirectMapped = 1;

    sc_signal<sc_dt::sc_uint<32>> address, data_in, data_out;
    sc_signal<bool> we, hit;
    Cache_Unit *cache_unit;

    // Process method
    void process() {
        while(true){
            wait();
            if(start.read()){
                int hits = 0;
                std::vector<Request> requests;
                std::set<uint32_t> written_addresses;
                std::unordered_map<uint32_t, uint32_t> addr_to_data;
                for (int i = 0; i < num_requests; ++i) {
                    Request req;
                    req.addr = rand() % 0xffff;  // Assuming addresses range between 0 and 1023
                    req.data = rand();  // Random data
                    req.we = rand() % 2;  // Randomly choose between read (0) and write (1)
                    if (req.we == 1) {
                        // Write request
                        written_addresses.insert(req.addr);
                        addr_to_data[req.addr] = req.data;  // Map address to data
                    } else {
                        // Read request
                        if (written_addresses.empty()) {
                            // If no addresses have been written to yet, force a write
                            req.we = 1;
                            written_addresses.insert(req.addr);
                            addr_to_data[req.addr] = req.data;  // Map address to data
                        } else {
                            // Ensure we read from a previously written address
                            auto it = written_addresses.begin();
                            std::advance(it, rand() % written_addresses.size());
                            req.addr = *it;
                            req.data = addr_to_data[req.addr];  // Retrieve last written data for the address
                        }
                    }

                    requests.push_back(req);

                    address.write(req.addr);
                    data_in.write(req.data);
                    we.write(req.we);
                    wait(10,SC_NS);
                    if(hit.read()){
                        hits++;
                    }
                    if(!req.we){
                        if(data_out.read() != addr_to_data[req.addr]){
                            printRequests(requests);
                            std::cout << "error after " << sizeof(requests) << std::endl;
                            break;
                        }
                    }
                }
                std::cout << "success, " << std::dec << hits << " hits" << std::endl;
            }
        }
    }

    void printRequests(const std::vector<Request>& requests) {
        for (const auto& request : requests) {
            std::cout << "Address: " << request.addr 
                    << ", Data: " << request.data 
                    << ", Write Enable: " << request.we << std::endl;
        }
    }

    ~TESTBENCH() {
        std::cout << "delete cache line" << std::endl;
        delete cache_unit; 
    }

    SC_HAS_PROCESS(TESTBENCH);

    TESTBENCH(sc_module_name name)
        : sc_module(name) {
            int offset_bits = log2(cache_line_width/4);
            int index_bits = log2(num_cachelines);
            cache_unit = new Cache_Unit("cache_unit",cache_line_width, num_cachelines, 100, 20, offset_bits,
                                                    index_bits, isDirectMapped);

            cache_unit->addr_in.bind(address);
            cache_unit->data_in.bind(data_in);
            cache_unit->data_out.bind(data_out);
            cache_unit->we_in.bind(we);
            cache_unit->hit_out.bind(hit);

            SC_THREAD(process);
            sensitive << start;
    }
};

int sc_main(int argc, char **argv) {
    // Initialize random seed
    srand(time(NULL));

    // Define signals
    sc_signal<bool> start;
    TESTBENCH testbench("testbench");
    testbench.start(start);

    start.write(false);
    sc_start(0, SC_NS);

    start.write(true);
    sc_start(1500000, SC_NS);

    return 0;
}