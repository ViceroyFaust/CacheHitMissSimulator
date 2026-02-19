#include <iostream>
#include <fstream>
#include "Cache.h"

using namespace std;

int main(int argc, char* argv[]) {
    Cache cache = Cache(32768, 4, 4);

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

    cout << "Hit rate: " << (double) hit / total << endl;

}