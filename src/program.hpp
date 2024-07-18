#ifndef PROGRAM_HPP
#define PROGRAM_HPP

#include "project.hpp"

extern "C" Result run_simulation(int cycles, int directMapped, unsigned cacheLines, unsigned cacheLineSize,
                                    unsigned cacheLatency, unsigned memoryLatency, size_t numRequests,
                                    struct Request *requests, const char *tracefile);

#endif //PROGRAM_HPP
