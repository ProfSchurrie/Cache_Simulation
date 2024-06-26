#ifndef H_STORAGE_HPP
#define H_STORAGE_HPP

#include <systemc>
#include "systemc.h"
#include <unordered_map>
using namespace sc_core;

template <int dataWidth>
SC_MODULE(STORAGE)
{
    sc_in<sc_bv<dataWidth>> data;
    sc_in<int> adress;
    sc_in<bool> we;

    sc_out<sc_bv<dataWidth>> result;

    std::unordered_map<int, sc_bv<dataWidth>> storage;

    SC_CTOR(STORAGE)
    {
        SC_THREAD(update);
        sensitive << we << data << adress;
    }

    void update()
    {
        while (true)
        {
            if (we)
            {
                storage[adress] = data;
            }
            else
            {
                if (storage.find(adress) == storage.end())
                {
                    // Alternatively set result to a default value - e.g. -1
                    throw std::invalid_argument("Accessing unwritten adress.");
                }
                result = storage[adress];
            }

            wait();
        }
    }
};

#endif
