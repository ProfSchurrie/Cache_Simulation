#ifndef CACHE_UNIT_DM_HPP
#define CACHE_UNIT_DM_HPP

#include <systemc.h>
using namespace sc_core;

struct Cache_Unit_DM : public sc_module {
    int cacheline_size;
    int cacheline_amount;

    Cache_Unit_DM(sc_module_name name, int cacheline_size, int cacheline_amount) : sc_module(name) {
        cacheline_size = cacheline_size;
        cacheline_amount = cacheline_amount;
        SC_METHOD(process);
        cout << "Test2";
    }

    void process() {
        cout << "Test1";
    }

    SC_HAS_PROCESS(Cache_Unit_DM)
}

int sc_main(int argc, char *argv[]) {
    Cache_Unit_DM cache_unit("test", 1337, 42);
    return EXIT_SUCCESS;
}

#endif // CACHE_UNIT_HPP