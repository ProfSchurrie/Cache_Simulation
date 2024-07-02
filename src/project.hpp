#ifndef PROJECT_H
#define PROJECT_H

struct Request {
    uint32_t addr ;
    uint32_t data ;
    int we ;
};

struct Result {
size_t cycles ;
size_t misses ;
size_t hits ;
size_t primitiveGateCount ;
 };

inline unsigned log2(unsigned a) {
    if (a <= 0 || (a & (a - 1)) != 0) {
        return -1; // Return -1 if a is not a power of 2
    }

    unsigned result = 0;
    while (a >>= 1) {
        result++;
    }
    return result;
}

#endif // PROJECT_H