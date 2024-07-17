#include <gtest/gtest.h>
#include <systemc.h>
#include "../src/sc_modules/storage.hpp"
#include "../src/sc_modules/cpu_unit.hpp"
#include "../src/sc_modules/cache_unit/cache_unit.hpp"
#include "../src/sc_modules/cache_line/cache_line_dm.hpp"
#include "../src/project.hpp"

// class CPU_Tests : public ::testing::Test {
// protected:
//     // Static attributes to be used in tests
//     static CPU_UNIT<16>* cpu;
//     static sc_signal<sc_uint<32>> address_in;
//     static sc_signal<sc_uint<32>> data_in;
//     static sc_signal<bool> we_in;
//     static sc_signal<sc_uint<32>> read_result_in;
//     static sc_signal<sc_uint<32>> address_out;
//     static sc_signal<sc_uint<32>> data_out;
//     static sc_signal<bool> we_out;
//     static sc_signal<sc_uint<32>> read_result_out;

//     // SetUpTestSuite method to initialize attributes
//     static void SetUpTestSuite() {
//         cpu = new CPU_UNIT<16>("cpu");

//         cpu->address(address_in);
//         cpu->data_in(data_in);
//         cpu->we_in(we_in);
//         cpu->read_result_in(read_result_in);
//         cpu->address_out(address_out);
//         cpu->data_out(data_out);
//         cpu->we_out(we_out);
//         cpu->read_result_out(read_result_out);
//     }

//     // TearDownTestSuite method to clean up if necessary
//     static void TearDownTestSuite() {
//         delete cpu;
//     }
// };

class Storage_Tests : public ::testing::Test {
protected:
    // Static attributes to be used in tests
    static STORAGE<32, 16>* storage;
    static sc_vector<sc_signal<sc_uint<32>>> data;
    static sc_signal<unsigned int> address_in;
    static sc_signal<bool> we;
    static sc_vector<sc_signal<sc_uint<32>>> result;

public:
    // SetUpTestSuite method to initialize attributes
    static void SetUpTestSuite() {
        storage = new STORAGE<32, 16>("storage");
        for(int i = 0; i < 4; i++){
            storage->data[i](data[i]);
            storage->result[i](result[i]);
        }
        storage->we(we);
        storage->address_in(address_in);
    }

    // TearDownTestSuite method to clean up if necessary
    static void TearDownTestSuite() {
        sc_stop();
        delete storage;
    }
};

class Cache_Line_Tests : public ::testing::Test {
protected:
    // Static attributes to be used in tests
    static CACHE_LINE_DM<16>* cache_line;
    static sc_vector<sc_signal<sc_uint<32>>> data_out;
    static sc_signal<unsigned int> tag_in;
    static sc_signal<bool> hit;
    static sc_signal<uint32_t> tag_out;

public:
    // SetUpTestSuite method to initialize attributes
    static void SetUpTestSuite() {
        cache_line = new CACHE_LINE_DM<16>("cache_line");
        for(int i = 0; i < 4; i++){
            cache_line->data_out[i](data_out[i]);
        }
        cache_line->hit(hit);
        cache_line->tag_in(tag_in);
        cache_line->tag_out(tag_out);
    }

    // TearDownTestSuite method to clean up if necessary
    static void TearDownTestSuite() {
        sc_stop();
        delete cache_line;
    }
};

class Cache_Unit_Tests : public ::testing::Test {
protected:
    // Static attributes to be used in tests
    static Cache_Unit<16>* cache_unit;
    static sc_signal<sc_uint<32>> data_in;
    static sc_signal<sc_uint<32>> address_in;
    static sc_signal<bool> we;
    static sc_signal<sc_uint<32>> data_out;

public:
    // SetUpTestSuite method to initialize attributes
    static void SetUpTestSuite() {
        cache_unit = nullptr;
        cache_unit->data_in(data_in);
        cache_unit->addr_in(address_in);
        cache_unit->we_in(we);
        cache_unit->data_out(data_out);
    }

    // TearDownTestSuite method to clean up if necessary
    static void TearDownTestSuite() {
        sc_stop();
        delete cache_unit;
    }
};