// tests/test_math_operations.cpp
#include <gtest/gtest.h>
#include <systemc.h>
// #include "../src/sc_modules/storage.hpp"
#include "../src/sc_modules/cache_line/cache_line_dm.hpp"
// #include "../src/sc_modules/cache_unit/cache_unit.hpp"
// #include "../src/project.hpp"
//#include "test_suits.h"

// CPU_UNIT* CPU_Tests::cpu = nullptr;
// sc_signal<sc_uint<32>> CPU_Tests::address_in;
// sc_signal<sc_uint<32>> CPU_Tests::data_in;
// sc_signal<bool> CPU_Tests::we_in;
// sc_signal<sc_uint<32>> CPU_Tests::read_result_in;
// sc_signal<sc_uint<32>> CPU_Tests::address_out;
// sc_signal<sc_uint<32>> CPU_Tests::data_out;
// sc_signal<bool> CPU_Tests::we_out;
// sc_signal<sc_uint<32>> CPU_Tests::read_result_out;

// TEST_F(CPU_Tests, RandomRequests) {
//     Request requests[20] = {
//         {0x1000, 0xDEADBEEF, 1},
//         {0x1004, 0xBEEFDEAD, 0},
//         {0x1008, 0x12345678, 1},
//         {0x100C, 0x87654321, 0},
//         {0x1010, 0x0A0B0C0D, 1},
//         {0x1014, 0x0D0C0B0A, 0},
//         {0x1018, 0xFFFFFFFF, 1},
//         {0x101C, 0x00000000, 0},
//         {0x1020, 0xABCDEF12, 1},
//         {0x1024, 0x12DEFABC, 0},
//         {0x1028, 0xCAFEBABE, 1},
//         {0x102C, 0xBABECAFE, 0},
//         {0x1030, 0x0BADF00D, 1},
//         {0x1034, 0x00FF00FF, 0},
//         {0x1038, 0xFF00FF00, 1},
//         {0x103C, 0x1234ABCD, 0},
//         {0x1040, 0xABCD1234, 1},
//         {0x1044, 0x13579BDF, 0},
//         {0x1048, 0x2468ACE0, 1},
//         {0x104C, 0x1A2B3C4D, 0}
//     };

//     int answers = 0;

//     for (const auto& request : requests) {
//         address_in.write(request.addr);
//         data_in.write(request.data);
//         we_in.write(request.we);
//         sc_start(10, SC_NS);
//         EXPECT_EQ(address_out.read(),request.addr);
//         EXPECT_EQ(data_out.read(),request.data);
//         EXPECT_EQ(we_out.read(),request.we == 1);
//         if(!request.we){
//             read_result_in.write(answers);
//             sc_start(10, SC_NS);
//             EXPECT_EQ(read_result_out.read(),answers);
//             answers++;
//         }
//         sc_start(10, SC_NS);
//     }
// }

// void printBinary(uint32_t value) {
//     for (int i = 31; i >= 0; --i) {
//         std::cout << ((value >> i) & 1);
//         if (i % 4 == 0) std::cout << ' '; // Add a space every 4 bits for readability
//     }
//     std::cout << std::endl;
// }

// Cache_Unit<16>* Cache_Unit_Tests::cache_unit = new Cache_Unit<16>("cache_unit", 4, 100, 20, 2, 2, 1);
// sc_signal<sc_uint<32>> Cache_Unit_Tests::data_in;
// sc_signal<sc_uint<32>> Cache_Unit_Tests::address_in;
// sc_signal<bool> Cache_Unit_Tests::we;
// sc_signal<sc_uint<32>> Cache_Unit_Tests::data_out;

// TEST_F(Cache_Unit_Tests, cache_unit_dm_test) {
    // Request requests[18] = {
    //     {0x00000004, 0xCAFEBABE, 1}, // Write to address 0x00000004
    //     {0x00000008, 0x12345678, 1}, // Write to address 0x00000008
    //     {0x0000000C, 0x87654321, 1}, // Write to address 0x0000000C
    //     {0x00000010, 0xABCDEF01, 1}, // Write to address 0x00000010
    //     {0x00000014, 0x01020304, 1}, // Write to address 0x00000014
    //     {0x00000018, 0x11223344, 1}, // Write to address 0x00000018
    //     {0x0000001C, 0x55667788, 1}, // Write to address 0x0000001C
    //     {0x00000020, 0x99AABBCC, 1}, // Write to address 0x00000020
    //     {0x00000024, 0xDDEEFF00, 1}, // Write to address 0x00000024

    //     {0x00000004, 0x0, 0}, // Read from address 0x00000004
    //     {0x00000008, 0x0, 0}, // Read from address 0x00000008
    //     {0x0000000C, 0x0, 0}, // Read from address 0x0000000C
    //     {0x00000010, 0x0, 0}, // Read from address 0x00000010
    //     {0x00000014, 0x0, 0}, // Read from address 0x00000014
    //     {0x00000018, 0x0, 0}, // Read from address 0x00000018
    //     {0x0000001C, 0x0, 0}, // Read from address 0x0000001C
    //     {0x00000020, 0x0, 0}, // Read from address 0x00000020
    //     {0x00000024, 0x0, 0}  // Read from address 0x00000024
    // };

//     std::unordered_map<int, sc_dt::sc_uint<32>> storage;

//     for(const auto& request:requests){
//         if(request.we){
//             storage[request.addr] = request.data;
//         }
//         address_in.write(request.addr);
//         data_in.write(request.data);
//         we.write(request.we);
//         sc_start(10, SC_NS);
//         if(!request.we){
//             EXPECT_EQ(data_out.read(),storage[request.addr]);
//         }
//     }
// }

// Definition of static members
// STORAGE<32, 16>* Storage_Tests::storage = nullptr;
// sc_vector<sc_signal<sc_uint<32>>> Storage_Tests::data("data", 4);
// sc_signal<unsigned int> Storage_Tests::address_in;
// sc_signal<bool> Storage_Tests::we;
// sc_vector<sc_signal<sc_uint<32>>> Storage_Tests::result("result", 4);

// struct Cachline_Request {
//     uint32_t addr ;
//     uint32_t* data ;
//     int we ;
// };

// uint32_t data_arr[4][4] = {{0xA1A1A1A1, 0xA2A2A2A2, 0xA1A1A1A3, 0xA1A1A1A4},
//     {0xB2B2B2B1, 0xB2B2B2B2, 0xB2B2B2B3, 0xB2B2B2B4},
//     {0xC3C3C3C1, 0xC3C3C3C2, 0xC3C3C3C3, 0xC3C3C3C4},
//     {0xD4D4D4D1, 0xD4D4D4D2, 0xD4D4D4D3, 0xD4D4D4D4}};

    // SystemC signals for each cache line
class Cache_Line_Tests : public ::testing::Test {
protected:
    static const int cache_line_width = 16; // 16 bytes
    static const int num_cache_lines = 8;

    sc_vector<sc_signal<unsigned int>> tag_in;
    sc_vector<sc_signal<bool>> hit;
    sc_vector<sc_vector<sc_signal<sc_dt::sc_uint<32>>>> data_out;
    sc_vector<sc_signal<uint32_t>> tag_out;

    CACHE_LINE_DM** cache_lines;

    void SetUp() override {
        tag_in.init(num_cache_lines);
        hit.init(num_cache_lines);
        data_out.init(num_cache_lines);
        for (int i = 0; i < num_cache_lines; ++i) {
            data_out[i].init(cache_line_width / 4);
        }
        tag_out.init(num_cache_lines);

        cache_lines = new CACHE_LINE_DM*[num_cache_lines];

        for (int i = 0; i < num_cache_lines; ++i) {
            cache_lines[i] = new CACHE_LINE_DM(sc_gen_unique_name("cache_line"), cache_line_width);
            cache_lines[i]->tag_in(tag_in[i]);
            cache_lines[i]->hit(hit[i]);
            for (int j = 0; j < cache_line_width / 4; ++j) {
                cache_lines[i]->data_out[j](data_out[i][j]);
            }
            cache_lines[i]->tag_out(tag_out[i]);
        }

        sc_start();
    }

    void TearDown() override {
        for (int i = 0; i < num_cache_lines; ++i) {
            delete cache_lines[i];
        }
        delete[] cache_lines;
        sc_stop();
    }
};

TEST_F(Cache_Line_Tests, MultipleCacheLines) {
    for (int i = 0; i < num_cache_lines; ++i) {
        uint32_t init_tag = 0xA5A5A5A5 + i;
        uint32_t init_data[cache_line_width / 4];
        for (int j = 0; j < cache_line_width / 4; ++j) {
            init_data[j] = (i + 1) * 10 + j;
        }
        cache_lines[i]->update(init_tag, init_data);

        tag_in[i].write(init_tag);
        sc_start(1, SC_NS);
        EXPECT_TRUE(hit[i].read());
        for (int j = 0; j < cache_line_width / 4; ++j) {
            EXPECT_EQ(data_out[i][j].read(), init_data[j]);
        }
        EXPECT_EQ(tag_out[i].read(), init_tag);

        tag_in[i].write(0x5A5A5A5A);
        sc_start(1, SC_NS);
        EXPECT_FALSE(hit[i].read());
        EXPECT_EQ(tag_out[i].read(), init_tag);
    }
}
// Definition of static members
// CACHE_LINE_DM* Cache_Line_Tests::cache_line = nullptr;
// sc_vector<sc_signal<sc_uint<32>>> Cache_Line_Tests::data_out("data_out", 4);
// sc_signal<unsigned int> Cache_Line_Tests::tag_in;
// sc_signal<bool> Cache_Line_Tests::hit;
// sc_signal<uint32_t> Cache_Line_Tests::tag_out;

// TEST_F(Cache_Line_Tests, cache_line_test) {
//     unsigned int addresses[4] = {0x1000, 0x2000, 0x3000, 0x4000};
//     for(const auto& addr:addresses){
//         int line = (addr >> 12) -1;
//         cache_line->update(addr >> 2, data_arr[line]);
//         for(int i = 0; i < 8; i++){
//             unsigned int tag = (addr + i) >> 2;
//             tag_in.write(tag);
//             sc_start(10, SC_NS);
//             EXPECT_TRUE(!hit.read() != i < 4);
//             EXPECT_EQ(tag_out.read(), (addr >> 2));
//             if(i < 4){
//                 for(int j = 0;  j < 4; j++){
//                     EXPECT_EQ(data_out[j].read(), data_arr[line][j]);
//                 }
//             }
//         }
//     }
// }

// TEST_F(Storage_Tests, Storage_Test) {
//     Cachline_Request requests[20] = {
//         // Write requests (address with last 2 bits 00, 01, 10, 11)
//         {0x1000, data_arr[0], 1}, // 0x1000, 0x1001, 0x1002, 0x1003
//         {0x2000, data_arr[1], 1}, // 0x2000, 0x2001, 0x2002, 0x2003
//         {0x3000, data_arr[2], 1}, // 0x3000, 0x3001, 0x3002, 0x3003
//         {0x4000, data_arr[3], 1}, // 0x4000, 0x4001, 0x4002, 0x4003

//         // Read requests from addresses previously written to
//         {0x1000, nullptr, 0},
//         {0x1001, nullptr, 0},
//         {0x1002, nullptr, 0},
//         {0x1003, nullptr, 0},
//         {0x2000, nullptr, 0},
//         {0x2001, nullptr, 0},
//         {0x2002, nullptr, 0},
//         {0x2003, nullptr, 0},
//         {0x3000, nullptr, 0},
//         {0x3001, nullptr, 0},
//         {0x3002, nullptr, 0},
//         {0x3003, nullptr, 0},
//         {0x4000, nullptr, 0},
//         {0x4001, nullptr, 0},
//         {0x4002, nullptr, 0},
//         {0x4003, nullptr, 0}
//     };
//     for(const auto& request:requests){
//         address_in.write(request.addr);
//         we.write(request.we);
//         if(request.we){
//             for(int i = 0; i < 4; i++){
//                 data[i].write(request.data[i]);
//             }
//         }
//         sc_start(10, SC_NS);
//         if(!request.we){
//             for(int i = 0; i < 4;i++){
//                 int line = (request.addr >> 12) -1;
//                 uint32_t val = data_arr[line][i];
//                 EXPECT_EQ(data_arr[line][i], storage->result[i].read());
//             }
//         }
//     }
// }

int sc_main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}