#ifndef CACHE_H
#define CACHE_H

#include <vector>

#include "Block_Set.h"

class Cache {
    unsigned long m_size;
    unsigned long m_block_size;
    unsigned int m_associativity;
    unsigned int m_number_of_blocks;
    unsigned int m_number_of_sets;
    std::vector<Block_Set> m_block_sets;
public:
    Cache(unsigned long size, unsigned long block_size, unsigned int associativity);
    bool access(unsigned long address);
};

#endif