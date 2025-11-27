#include <stdio.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include <map>

using namespace std;

void blocks(vector<pair<long long, long long>> files, vector<long long> space, vector<long long> &block) {
    for (long long i = 0; i < files.size(); i++) {
        for (long long j = 0; j < files[i].first; j++) {
            block.push_back(files[i].second);
        }
        for (long long j = 0; j < space[i]; j++) {
            block.push_back(-1);
        }
    }
}

void csere(vector<pair<long long, long long>> &files, vector<long long> &space) {
    space.push_back(0);
    for (long long k = files.size()-1; k > -1; k--) {
        long long i = 0;
        for (long long l = files.size()-1; l > -1; l--) {
            if (files[l].second == k) {
                i = l;
                break;
            }
        }

        long long j = 0;
        while (j < space.size() && files[i].first > space[j]) {
            j++;
        }

        if (j == space.size() || j >= i) {
            continue;
        }

        space[i] += space[i-1] + files[i].first;
        space.erase(space.begin() + i-1);
        space.insert(space.begin() + j + 1, space[j]-files[i].first);
        space[j] = 0;

        files.insert(files.begin() + (j + 1), files[i]);
        files.erase(files.begin() + i+1);
    }
}

void kiir(vector<long long> block) {
    for (long long i = 0; i < block.size(); i++) {
        cout << block[i];
    }
}

int main()
{
    string filename = "C:\\Users\\heszt\\Programs\\AdventOfCode\\Day9\\day9_input.txt";   // day9_input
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

    vector<pair<long long, long long>> files;
    vector<long long> space;
    for (long long i = 0; i < terkep.size(); i++) {
        if ((i+1)%2 == 0) {
            space.push_back(terkep[i]);
        }
        else {
            pair<long long, long long> p;
            p.first = terkep[i];
            p.second = files.size();
            files.push_back(p);
        }
    }

    csere(files, space);

    vector<long long> block;
    blocks(files, space, block);
    // kiir(block);
    // cout << endl;

    long long ossz = 0;
    for (long long i = 0; i < block.size(); i++) {
        if (block[i] != -1) {
            ossz += block[i]*i;
        }
    }

    cout << ossz << endl;

 return 0;
}