#include <stdint.h>
#include <systemc>
#include "project.hpp"
#include "program.hpp"
#include "sc_modules/cpu_unit.hpp"

extern "C" struct Result run_simulation(int cycles, int directMapped, unsigned cacheLines, unsigned cacheLineSize,
                                        unsigned cacheLatency, unsigned memoryLatency, size_t numRequests,
                                        struct Request requests[], const char *tracefile) {
    sc_clock clk("clk", sc_time(1, SC_NS));

    CPU_UNIT cpu_unit("cpu_unit", cycles, directMapped != 0, cacheLines, cacheLineSize, cacheLatency, memoryLatency,
                      numRequests, requests);
    cpu_unit.clk.bind(clk);

    sc_trace_file *trace;
    if (tracefile != nullptr) {
        trace = sc_create_vcd_trace_file(tracefile);
        sc_trace(trace, clk, "clk");

        // cpu unit
        sc_trace(trace, cpu_unit.address, "cpu_unit_address");
        sc_trace(trace, cpu_unit.data_in, "cpu_unit_data_in");
        sc_trace(trace, cpu_unit.data_out, "cpu_unit_data_out");
        sc_trace(trace, cpu_unit.we, "cpu_unit_we");
        sc_trace(trace, cpu_unit.hit, "cpu_unit_hit");

        // cache unit
        sc_trace(trace, cpu_unit.cache_unit->we_in, "cache_unit_we_in");
        sc_trace(trace, cpu_unit.cache_unit->addr_in, "cache_unit_addr_in");
        sc_trace(trace, cpu_unit.cache_unit->data_in, "cache_unit_data_in");
        sc_trace(trace, cpu_unit.cache_unit->cache_hits, "cache_unit_cache_hits");
        sc_trace(trace, cpu_unit.cache_unit->index_in, "cache_unit_index_in");
        sc_trace(trace, cpu_unit.cache_unit->data_out, "cache_unit_data_out");
        sc_trace(trace, cpu_unit.cache_unit->hit_out, "cache_unit_hit_out");
        sc_trace(trace, cpu_unit.cache_unit->read_out, "cache_unit_read_out");
        sc_trace(trace, cpu_unit.cache_unit->cache_trigger_out, "cache_unit_cache_trigger_out");
        sc_trace(trace, cpu_unit.cache_unit->ri, "cache_unit_ri");
        sc_trace(trace, cpu_unit.cache_unit->index_out, "cache_unit_index_out");
        sc_trace(trace, cpu_unit.cache_unit->addr_out, "cache_unit_addr_out");
        sc_trace(trace, cpu_unit.cache_unit->we_out, "cache_unit_we_out");

        for (int i = 0; i < cacheLineSize / 4; ++i) {
            sc_trace(trace, cpu_unit.cache_unit->memline_in[i], "cache_unit_memline_in_" + std::to_string(i));
            sc_trace(trace, cpu_unit.cache_unit->cache_data_out[i], "cache_unit_cache_data_out_" + std::to_string(i));
            sc_trace(trace, cpu_unit.cache_unit->memline_out[i], "cache_unit_memline_out_" + std::to_string(i));
        }

        // cache
        sc_trace(trace, cpu_unit.cache_unit->cache->tag, "cache_tag");
        sc_trace(trace, cpu_unit.cache_unit->cache->index_in, "cache_index_in");
        sc_trace(trace, cpu_unit.cache_unit->cache->trigger_in, "cache_trigger_in");
        sc_trace(trace, cpu_unit.cache_unit->cache->ri, "cache_ri");
        sc_trace(trace, cpu_unit.cache_unit->cache->hit_out, "cache_hit_out");
        sc_trace(trace, cpu_unit.cache_unit->cache->index_out, "cache_index_out");

        for (int i = 0; i < cacheLineSize / 4; ++i) {
            sc_trace(trace, cpu_unit.cache_unit->cache->my_data_out[i], "cache_my_data_out_" + std::to_string(i));
        }

        for (int i = 0; i < cacheLines; ++i) {
            sc_trace(trace, cpu_unit.cache_unit->cache->hit[i], "cache_hit_" + std::to_string(i));
            sc_trace(trace, cpu_unit.cache_unit->cache->tag_in[i], "cache_tag_in_" + std::to_string(i));
            sc_trace(trace, cpu_unit.cache_unit->cache->trigger[i], "cache_trigger_" + std::to_string(i));
            sc_trace(trace, cpu_unit.cache_unit->cache->tag_out[i], "cache_tag_out_" + std::to_string(i));

            for (int j = 0; j < cacheLineSize / 4; ++j) {
                sc_trace(trace, cpu_unit.cache_unit->cache->data_out[i][j],
                         "cache_data_out_" + std::to_string(i) + "_" + std::to_string(j));
            }

            // cache line
            sc_trace(trace, cpu_unit.cache_unit->cache->cache_lines[i]->tag_in,
                     "cache_line_" + std::to_string(i) + "_tag_in");
            sc_trace(trace, cpu_unit.cache_unit->cache->cache_lines[i]->trigger,
                     "cache_line_" + std::to_string(i) + "_trigger");
            sc_trace(trace, cpu_unit.cache_unit->cache->cache_lines[i]->hit,
                     "cache_line_" + std::to_string(i) + "_hit");
            sc_trace(trace, cpu_unit.cache_unit->cache->cache_lines[i]->tag_out,
                     "cache_line_" + std::to_string(i) + "_tag_out");

            for (int j = 0; j < cacheLineSize / 4; ++j) {
                sc_trace(trace, cpu_unit.cache_unit->cache->cache_lines[i]->data_out[j],
                         "cache_line_" + std::to_string(i) + "_data_out_" + std::to_string(j));
            }
        }

        // memory
        sc_trace(trace, cpu_unit.cache_unit->memory->address_in, "memory_address_in");
        sc_trace(trace, cpu_unit.cache_unit->memory->we, "memory_we");

        for (int i = 0; i < cacheLineSize / 4; ++i) {
            sc_trace(trace, cpu_unit.cache_unit->memory->data[i], "memory_data_" + std::to_string(i));
            sc_trace(trace, cpu_unit.cache_unit->memory->result[i], "memory_result_" + std::to_string(i));
        }
    }

    sc_start(cycles * 1, SC_NS);

    if (tracefile != nullptr) {
        sc_close_vcd_trace_file(trace);
    }

    /// Calculation of primitive gate count -> transistors
    /// Assumptions: AND-Gate = 6 transistors, XOR-Gate = 10 transistors, 1 bit of SRAM = 6 transistors
    int offset_bits = log2(cacheLineSize / 4);
    int index_bits = log2(cacheLines);
    int tag_bits = 0;
    if (directMapped) {
        tag_bits = 32 - index_bits - offset_bits;
    } else {
        tag_bits = 32 - offset_bits;
    };
    /// SRAM cells per cache line = tag & data bits
    size_t gate_count = cacheLines * (6 * (tag_bits + 8 * cacheLineSize));
    /// Comparator for tags in each cache line (XOR/n + n-1 AND) + AND-Gate for all data bits of cache-line if
    /// comparison is successful
    gate_count = gate_count + cacheLines * ((tag_bits * 10 + (tag_bits - 1) * 6) + cacheLineSize * 8 * 6);
    /// Offset mask once for result of search -> n AND & log2(CacheLines) AND
    gate_count = gate_count + 6 * (cacheLineSize * 8 + log2(cacheLines));
    /// Write mechanism to whole cache line -> AND for tag- & data-bits
    gate_count = gate_count + cacheLines * (tag_bits + cacheLineSize * 8) * 6;
    if (directMapped) {
        /// Index selection by index_bits * AND gates for each cache line
        gate_count = gate_count + cacheLines * index_bits * 6;
    } else {
        /// Shift registers with log2(cacheLines) bits for hardware-LRU-implementation + ~20 transistors for
        /// increment/decrement of registers
        gate_count = gate_count + cacheLines * (log2(cacheLines) * 6 + 20);
        /// Comparator logic for shift registers -> n XOR gates & n-1 AND gates per shifting register
        gate_count = gate_count + cacheLines * (10 * log2(cacheLines) + (log2(cacheLines) - 1) * 6);
    }


    Result res;
    res.cycles = cpu_unit.earlyFinished ? SIZE_MAX : cpu_unit.elapsed_cycles;
    res.hits = cpu_unit.hits;
    res.misses = cpu_unit.misses;
    res.primitiveGateCount = gate_count;
    return res;
}

int sc_main(int argc, char *argv[]) {
    Request requests[22] = {
        {5, 55, 1},  {14, 0, 1}, // Write to address 0x00000004
        {15, 1, 1}, // Write to address 0x00000008
        {16, 0, 1}, // Write to address 0x0000000C
        {17, 0, 1}, // Write to address 0x00000010
        {18, 0, 1}, // Write to address 0x00000014
        {19, 1, 1}, // Write to address 0x00000018
        {20, 1, 1}, // Write to address 0x0000001C
        {21, 1, 1}, // Write to address 0x00000020
        {22, 0, 1}, // Write to address 0x00000024
        {23, 1, 1}, // Write to address 0x00000024
        {24, 0, 1}, // Write to address 0x00000024
        {25, 1, 1}, // Write to address 0x00000024
        {26, 1, 1}, // Write to address 0x00000024
        {27, 0, 1}, // Write to address 0x00000024
        {28, 1, 1}, // Write to address 0x00000024
        {29, 1, 1}, // Write to address 0x00000024
        {30, 1, 1}, // Write to address 0x00000024
        {31, 0, 1}, // Write to address 0x00000024
        {32, 0, 1}, // Write to address 0x00000024
        {33, 1, 1}, // Write to address 0x00000024

        {5, 0x0, 0}, // Read from address 0x00000004
    };
    run_simulation(100000, 1, 16, 8, 20, 100, 22, requests, nullptr);

    return 0;
}
