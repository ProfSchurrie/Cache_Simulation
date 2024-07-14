#include <gtest/gtest.h>
#include <systemc.h>
#include "../src/sc_modules/storage.hpp"
#include "../src/sc_modules/cpu_unit.hpp"
#include "../src/sc_modules/cache_unit/cache_unit.hpp"
#include "../src/sc_modules/cache_line/cache_line_dm.hpp"
#include "../src/project.hpp"

class CPU_Tests : public ::testing::Test {
protected:
    // Static attributes to be used in tests
    static CPU_unit* cpu;
    static sc_signal<sc_uint<32>> address_in;
    static sc_signal<sc_uint<32>> data_in;
    static sc_signal<bool> we_in;
    static sc_signal<sc_uint<32>> read_result_in;
    static sc_signal<sc_uint<32>> address_out;
    static sc_signal<sc_uint<32>> data_out;
    static sc_signal<bool> we_out;
    static sc_signal<sc_uint<32>> read_result_out;

    // SetUpTestSuite method to initialize attributes
    static void SetUpTestSuite() {
        cpu = new CPU_unit("cpu");

        cpu->address_in(address_in);
        cpu->data_in(data_in);
        cpu->we_in(we_in);
        cpu->read_result_in(read_result_in);
        cpu->address_out(address_out);
        cpu->data_out(data_out);
        cpu->we_out(we_out);
        cpu->read_result_out(read_result_out);
    }

    // TearDownTestSuite method to clean up if necessary
    static void TearDownTestSuite() {
        delete cpu;
    }
};

class Storage_Tests : public ::testing::Test {
protected:
    // Static attributes to be used in tests
    static STORAGE<32>* storage;
    static sc_vector<sc_signal<sc_uint<32>>> data;
    static sc_signal<int> address_in;
    static sc_signal<bool> we;
    static sc_vector<sc_signal<sc_uint<32>>> result;

    // SetUpTestSuite method to initialize attributes
    static void SetUpTestSuite() {
        storage = new STORAGE<32>("storage", 16);
        for(int i = 0; i < 4; i++){
            storage->data[i](data[i]);
            storage->result[i](result[i]);
        }
        storage->we(we);
        storage->address_in(address_in);
    }

    // TearDownTestSuite method to clean up if necessary
    static void TearDownTestSuite() {
        delete storage;
    }
};