#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>
#include "Cache.h"

using namespace std;

void simple_test(unsigned long size, unsigned long block_size, unsigned int associativity) {
    Cache cache = Cache(size, block_size, associativity);

    ifstream infile("in/random.txt");
    string line;

    unsigned long hit = 0;
    unsigned long total = 0;
    unsigned long address;
    while (getline(infile, line)) {
        address = stoul(line, nullptr, 16);
        if (cache.access(address)) hit++;
        total++;
    }
    infile.close();

    cout << "Hit rate 1st loop: " << (double) hit / total << endl;

    hit = 0;
    total = 0;
    infile = ifstream("in/random.txt");
    while (getline(infile, line)) {
        address = stoul(line, nullptr, 16);
        if (cache.access(address)) hit++;
        total++;
    }
    infile.close();

    cout << "Hit rate 2nd loop: " << (double) hit / total << "\n" << endl;
}

// Creates a vector filled with zeroes 
vector<int> zero_range(long range) {
  vector<int> to_return = vector<int>();
  for (long i = 0; i < range; i++) {
    to_return.push_back(0);
  }
  return to_return;
}

void eratosthenes_test(long upperBound) {
  unsigned long hits = 0;
  unsigned long accesses = 0;
  long upperBoundSquareRoot = (long) std::sqrt(upperBound);
  vector<int> isComposite = zero_range(upperBound + 1);
  Cache cache = Cache(262144, 64, 8);
  for (long m = 2; m <= upperBoundSquareRoot; m++) {
    // check for hit on read of isComposite[m]
    if (cache.access((unsigned long)(&(isComposite[m])))) hits++;
    accesses++;
    if (!isComposite[m]) {
      for (long k = m * m; k <= upperBound; k += m) {
        // check for hit on read of isComposite[k]
        if (cache.access((unsigned long)(&(isComposite[k])))) hits++;
        accesses++;
        isComposite[k] = true;
        // check for hit on write of isComposite[k]
        if (cache.access((unsigned long)(&(isComposite[k])))) hits++;
        accesses++;
      }
    }
  }
  cout << "===Test for Range " << upperBound << "===\n";
  cout << "Hits:             " << hits << "\n";
  cout << "Accesses:         " << accesses << "\n";
  cout << "Hit/Access Ratio: " << (double) hits / accesses << "\n";
  cout << endl;
}

int main(int argc, char* argv[]) {
  cout << "SER 450 - Project 5 - Danylo Rybchynskyi\n" << endl;
  //simple_test(16384, 32, 4);
  //simple_test(32786, 64, 4);
  //simple_test(8192, 64, 8);
  //eratosthenes_test(100000);
  //eratosthenes_test(1000000);
  //eratosthenes_test(10000000);
}