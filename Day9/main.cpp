#include <stdio.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include <map>

using namespace std;

long long blocks(vector<int> terkep, vector<long long> &block) {
    long long s = 0;
    long long db = 0;
    for (long long i = 0; i < terkep.size(); i++) {
        for (long long j = 0; j < terkep[i]; j++) {
            if ((i+1)%2 == 0) {
                block.push_back(-1);
            }
            else {
                block.push_back(s);
                db++;
            }
        }
        if ((i+1)%2 == 1) {
            s++;
        }
    }
    return db;
}

void atrendez(vector<long long> block, vector<long long> &block2) {
    for (long long i = 0; i < block2.size(); i++) {
        if (block[i] != -1) {
            block2[i] = block[i];
        } else {
            long long j = block.size()-1;
            while (block[j] == -1) {
                j--;
            }
            block2[i] = block[j];
            block.erase(block.begin()+j);
        }
    }
}

void kiir(vector<long long> block) {
    for (long long i = 0; i < block.size(); i++) {
        cout << block[i];
    }
}

int main()
{
    string filename = "C:\\Users\\heszt\\Programs\\AdventOfCode\\Day9\\test.txt";   // day9_input
    ifstream input(filename);
    if (!input.is_open()) {
        cout << "Nem sikerült megnyitni a fájlt!" << endl;
        return 1;
    }

    vector<int> terkep;
    string line;
    while (getline(input, line)) {
        char c;
        stringstream ss(line);

        while (ss >> c) {
            int digit = c - '0';
            terkep.push_back(digit);
        }
    }
    input.close();

    // Part 1
    vector<long long> block;
    long long db = blocks(terkep, block);

    vector<long long> block2(db);
    atrendez(block, block2);

    long long ossz = 0;
    for (long long i = 0; i < block2.size(); i++) {
        ossz += block2[i]*i;
    }

    cout << ossz << endl;

 return 0;
}