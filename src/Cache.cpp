#include "Cache.h"

Cache::Cache(unsigned long size, unsigned long block_size, unsigned int associativity) {
    m_size = size;
    m_block_size = block_size;
    m_associativity = associativity;


}