#ifndef CACHE_H
#define CACHE_H

#include "Block.h"

class Cache {
    unsigned long m_size;
    unsigned long m_block_size;
    unsigned int m_associativity;
public:
    bool access(unsigned long address);
    Cache(unsigned long size, unsigned long block_size, unsigned int associativity);
};

#endif