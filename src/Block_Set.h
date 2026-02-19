#ifndef BLOCK_SET_H
#define BLOCK_SET_H

#include <vector>
#include "Block.h"

class Block_Set {
    size_t m_number_of_blocks;
    std::vector<Block> m_blocks;
    int find_in_blocks(unsigned long tag);
public:
    Block_Set(size_t number_of_buckets);
    bool access(unsigned long tag);
};

#endif