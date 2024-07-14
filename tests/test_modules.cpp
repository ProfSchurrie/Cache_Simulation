// tests/test_math_operations.cpp
#include <gtest/gtest.h>
#include <systemc.h>
#include "../src/sc_modules/storage.hpp"
#include "../src/sc_modules/cpu_unit.hpp"
#include "../src/sc_modules/cache_unit/cache_unit.hpp"
#include "../src/sc_modules/cache_line/cache_line_dm.hpp"
#include "../src/project.hpp"
#include "test_suits.h"

CPU_unit* CPU_Tests::cpu = nullptr;
sc_signal<sc_uint<32>> CPU_Tests::address_in;
sc_signal<sc_uint<32>> CPU_Tests::data_in;
sc_signal<bool> CPU_Tests::we_in;
sc_signal<sc_uint<32>> CPU_Tests::read_result_in;
sc_signal<sc_uint<32>> CPU_Tests::address_out;
sc_signal<sc_uint<32>> CPU_Tests::data_out;
sc_signal<bool> CPU_Tests::we_out;
sc_signal<sc_uint<32>> CPU_Tests::read_result_out;

TEST_F(CPU_Tests, RandomRequests) {
    Request requests[20] = {
        {0x1000, 0xDEADBEEF, 1},
        {0x1004, 0xBEEFDEAD, 0},
        {0x1008, 0x12345678, 1},
        {0x100C, 0x87654321, 0},
        {0x1010, 0x0A0B0C0D, 1},
        {0x1014, 0x0D0C0B0A, 0},
        {0x1018, 0xFFFFFFFF, 1},
        {0x101C, 0x00000000, 0},
        {0x1020, 0xABCDEF12, 1},
        {0x1024, 0x12DEFABC, 0},
        {0x1028, 0xCAFEBABE, 1},
        {0x102C, 0xBABECAFE, 0},
        {0x1030, 0x0BADF00D, 1},
        {0x1034, 0x00FF00FF, 0},
        {0x1038, 0xFF00FF00, 1},
        {0x103C, 0x1234ABCD, 0},
        {0x1040, 0xABCD1234, 1},
        {0x1044, 0x13579BDF, 0},
        {0x1048, 0x2468ACE0, 1},
        {0x104C, 0x1A2B3C4D, 0}
    };

    int answers = 0;

    for (const auto& request : requests) {
        address_in.write(request.addr);
        data_in.write(request.data);
        we_in.write(request.we);
        sc_start(10, SC_NS);
        EXPECT_EQ(address_out.read(),request.addr);
        EXPECT_EQ(data_out.read(),request.data);
        EXPECT_EQ(we_out.read(),request.we == 1);
        if(!request.we){
            read_result_in.write(answers);
            sc_start(10, SC_NS);
            EXPECT_EQ(read_result_out.read(),answers);
            answers++;
        }
        sc_start(10, SC_NS);
    }
}

// Definition of static members
STORAGE<32>* Storage_Tests::storage = nullptr;
sc_vector<sc_signal<sc_uint<32>>> Storage_Tests::data("data", 4);
sc_signal<int> Storage_Tests::address_in;
sc_signal<bool> Storage_Tests::we;
sc_vector<sc_signal<sc_uint<32>>> Storage_Tests::result("result", 4);

struct Cachline_Request {
    uint32_t addr ;
    uint32_t* data ;
    int we ;
};

TEST_F(Storage_Tests, Storage_Test) {
    std::cout << "storage test" << std::endl;
    uint32_t data_arr[4][4] = {{0xA1A1A1A1, 0xA2A2A2A2, 0xA1A1A1A3, 0xA1A1A1A4},
    {0xB2B2B2B1, 0xB2B2B2B2, 0xB2B2B2B3, 0xB2B2B2B4},
    {0xC3C3C3C1, 0xC3C3C3C2, 0xC3C3C3C3, 0xC3C3C3C4},
    {0xD4D4D4D1, 0xD4D4D4D2, 0xD4D4D4D3, 0xD4D4D4D4}};

    Cachline_Request requests[20] = {
        // Write requests (address with last 2 bits 00, 01, 10, 11)
        {0x1000, data_arr[0], 1}, // 0x1000, 0x1001, 0x1002, 0x1003
        {0x2000, data_arr[1], 1}, // 0x2000, 0x2001, 0x2002, 0x2003
        {0x3000, data_arr[2], 1}, // 0x3000, 0x3001, 0x3002, 0x3003
        {0x4000, data_arr[3], 1}, // 0x4000, 0x4001, 0x4002, 0x4003

        // Read requests from addresses previously written to
        {0x1000, nullptr, 0},
        {0x1001, nullptr, 0},
        {0x1002, nullptr, 0},
        {0x1003, nullptr, 0},
        {0x2000, nullptr, 0},
        {0x2001, nullptr, 0},
        {0x2002, nullptr, 0},
        {0x2003, nullptr, 0},
        {0x3000, nullptr, 0},
        {0x3001, nullptr, 0},
        {0x3002, nullptr, 0},
        {0x3003, nullptr, 0},
        {0x4000, nullptr, 0},
        {0x4001, nullptr, 0},
        {0x4002, nullptr, 0},
        {0x4003, nullptr, 0}
    };
    for(const auto& request:requests){
        address_in.write(request.addr);
        we.write(request.we);
        if(request.we){
            for(int i = 0; i < 4; i++){
                data[i].write(request.data[i]);
            }
        }
        sc_start(10, SC_NS);
        if(!request.we){
            for(int i = 0; i < 4;i++){
                int line = (request.addr>>24) - 1;
                std::cout << "line: " << line << std::endl;
                std::cout << "val: " << data_arr[line, i] << std::endl;
                std::cout << "rec: " << storage->result[i].read() << std::endl;
                EXPECT_EQ(data_arr[(request.addr>>24) - 1][i], storage->result[i].read());
            }
        }
        sc_start(10, SC_NS);
    }
}


int sc_main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}