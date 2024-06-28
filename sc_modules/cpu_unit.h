#ifndef CPU_UNIT_H
#define CPU_UNIT_H

#include <systemc.h>

SC_MODULE(CPU_unit) {
    // Ports
    sc_in<sc_uint<32>> address_in;
    sc_in<sc_uint<8>> data_in;
    sc_in<sc_uint<1>> we_in;
    sc_out<sc_uint<8>> read_result_in;
    sc_out<sc_uint<32>> address_out;
    sc_out<sc_uint<8>> data_out;
    sc_out<sc_uint<1>> we_out;
    sc_out<sc_uint<8>> read_result_out;

    // Prozessdeklaration
    void process() {
        while(true){
            wait(we_in.value_changed_event());
            address_out.write(address_in.read());
            data_out.write(data_in.read());
            we_out.write(we_in.read());
            if(we_in.read() == 0){
                wait(read_result_in.value_changed_event());
                read_result_out.write(read_result_in.read()); 
            }
        }
    }

    // Konstruktor
    SC_CTOR(CPU_unit) {
        SC_THREAD(process);
        sensitive << we_in; 
    }
};

#endif // CPU_UNIT_H