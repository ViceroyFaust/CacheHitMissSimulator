#include "Cache.h"

Cache::Cache(unsigned long size, unsigned long block_size, unsigned int associativity) {
    m_size = size;
    m_block_size = block_size;
    m_associativity = associativity;

    unsigned long number_of_blocks = size / block_size;
    unsigned int blocks_per_set = number_of_blocks /  associativity;

    for (int i = 0; i < associativity; i++) {
        Block_Set bset = Block_Set(blocks_per_set);
        m_block_sets.push_back(bset);
    }

}