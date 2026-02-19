#include "Cache.h"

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

}
