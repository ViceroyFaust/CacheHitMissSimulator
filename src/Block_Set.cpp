#include <algorithm>

#include "Block_Set.h"

int Block_Set::find_in_blocks(unsigned long tag) {
    for (int i = 0; i < m_blocks.size(); i++) {
        if (m_blocks[i].m_tag == tag) return i;
    }
    return -1;
}

Block_Set::Block_Set(size_t number_of_blocks) {
  m_number_of_blocks = number_of_blocks;
}

// Returns true for hit, false for miss
bool Block_Set::access(unsigned long tag) {
    Block block = Block();
    block.m_tag = tag;
    // Check if the block is already present
    int block_index = find_in_blocks(tag);
    // If present, remove the block from the history and push back
    if (block_index >= 0) {
        m_blocks.erase(m_blocks.begin() + block_index);
        m_blocks.push_back(block);
        return true;
    }

    // If not present
    // If the maximum number of blocks is not in use, push_back
    if (m_blocks.size() < m_number_of_blocks) {
        m_blocks.push_back(block);
        return false;
    }

    // Block is not present and all blocks are in use so remove LRU
    m_blocks.erase(m_blocks.begin());
    m_blocks.push_back(block);

    return false;
}
