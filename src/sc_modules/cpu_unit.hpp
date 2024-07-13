#ifndef CPU_UNIT_HPP
#define CPU_UNIT_HPP

#include <systemc.h>

SC_MODULE(CPU_unit) {
    // Ports
    sc_in<sc_uint<32>> address_in;
    sc_in<sc_uint<32>> data_in;
    sc_in<bool> we_in;
    sc_in<sc_uint<32>> read_result_in;
    sc_out<sc_uint<32>> address_out;
    sc_out<sc_uint<32>> data_out;
    sc_out<bool> we_out;
    sc_out<sc_uint<32>> read_result_out;

    // Process declaration
    void process() {
        while (true) {
            wait(we_in.value_changed_event());
            address_out.write(address_in.read());
            data_out.write(data_in.read());
            we_out.write(we_in.read());
            if (!we_in.read()) {
                wait(read_result_in.value_changed_event());
                read_result_out.write(read_result_in.read());
            }
        }
    }

    // Constructor
    SC_CTOR(CPU_unit) {
        SC_THREAD(process);
        sensitive << we_in;
    }
};

#endif // CPU_UNIT_HPP