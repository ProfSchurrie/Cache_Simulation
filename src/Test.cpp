#include <systemc.h>
#include "sc_modules/cache/cache.hpp"

int sc_main(int argc, char **argv) {
    // Define signals
    sc_signal<unsigned int> tag;
    sc_signal<int> index_in;
    sc_signal<bool> hit_out;
    sc_vector<sc_signal<sc_dt::sc_uint<32>>> my_data_out("my_data_out", 4); // Assuming cache_line_width / 4 = 4

    int cache_line_width = 16;
    int num_cache_lines = 4;

    // Instantiate CACHE module
    CACHE cache("cache", cache_line_width, num_cache_lines);
    cache.tag(tag);
    cache.index_in(index_in);
    cache.hit_out(hit_out);
    for (int i = 0; i < 4; ++i) {
        cache.my_data_out[i](my_data_out[i]);
    }

    // Initialize the SystemC kernel
    sc_start(SC_ZERO_TIME);

    // Test case 1: Write and read back a cache line
    uint32_t data1[] = {0xDEADBEEF, 0xCAFEBABE, 0xFACEFEED, 0xFACEFEED};
    cache.update(0x1, data1, 0);

    // Read from cache line 0
    tag.write(0x1);
    index_in.write(0);
    sc_start(100, SC_NS); // Allow time for signals to propagate

    // Check hit and data
    std::cout << "Test case 1: ";
    if (hit_out.read() == true) {
        std::cout << "Cache hit" << std::endl;
    } else {
        std::cout << "Cache miss" << std::endl;
    }

    for (int i = 0; i < cache_line_width / 4; ++i) {
        std::cout << "Data[" << i << "]: " << my_data_out[i].read().to_string(SC_HEX) << std::endl;
    }

    // Test case 2: Read from an empty cache line
    tag.write(0x2);
    index_in.write(1);
    sc_start(100, SC_NS); // Allow time for signals to propagate

    // Check hit and data
    std::cout << "Test case 2: ";
    if (hit_out.read() == true) {
        std::cout << "Cache hit" << std::endl;
    } else {
        std::cout << "Cache miss" << std::endl;
    }
    return 0;
}