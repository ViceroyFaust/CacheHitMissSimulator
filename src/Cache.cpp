#include "Cache.h"

#include <cmath>

Cache::Cache(unsigned long size, unsigned long block_size, unsigned int associativity) {
  m_size = size;
  m_block_size = block_size;
  m_associativity = associativity;

  m_number_of_blocks = size / block_size;
  m_number_of_sets = m_number_of_blocks / associativity;

  for (unsigned int i = 0u; i < m_number_of_sets; i++) {
    m_block_sets.push_back(Block_Set(associativity));
  }
}

bool Cache::access(unsigned long address) {
    int word_index_bits = (int) (std::log(m_block_size) / std::log(2));
    address >>= word_index_bits; // remove the "padding"
    unsigned int index_bits = (unsigned int) (std::log(m_number_of_sets) / std::log(2.0));
    unsigned long index_mask = (1 << index_bits) - 1;
    unsigned long index = address & index_mask;
    return m_block_sets[index].access(address >> index_bits);
}
