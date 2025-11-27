#include <stdio.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include <map>
/* demo.c:  My first C program on a Linux */

using namespace std;

void bejaras(const vector<vector<char>> &terkep, map<char, vector<pair<int,int>>> &antenna) {
    for (int i = 0; i < terkep.size(); i++) {
        for (int j = 0; j < terkep[i].size(); j++) {
            char c = terkep[i][j];
            pair<int,int> idx = {i,j};

            if (c != '.') {
                if (antenna.find(c) == antenna.end()) {
                    antenna[c] = vector<pair<int, int>>{idx};
                } else {
                    antenna[c].push_back(idx);
                }
            }
        }
    }
}

void antinodes(vector<vector<char>>& terkep, map<char, vector<pair<int,int>>> antenna, int& ossz) {
    for (auto [key, idxs]: antenna) {
        for (int i=0; i < idxs.size(); i++) {
            for (int j=i+1; j < idxs.size(); j++) {
                int x = abs(idxs[i].first - idxs[j].first);
                int y = abs(idxs[i].second - idxs[j].second);

                int a, b, c, d;
                if (idxs[i].first < idxs[j].first) {    // függő
                    a = idxs[i].first - x;
                    b = idxs[j].first + x;
                } else {
                    b = idxs[j].first - x;
                    a = idxs[i].first + x;
                }

                if (idxs[i].second < idxs[j].second) {  // vízsz
                    c = idxs[i].second - y;
                    d = idxs[j].second + y;
                } else {
                    d = idxs[j].second - y;
                    c = idxs[i].second + y;
                }

                // a-c; b-d
                if (!(a < 0 || c < 0 || a > terkep.size()-1 || c > terkep[0].size()-1)
                    && terkep[a][c] != '#') {
                        terkep[a][c] = '#';
                        ossz++;
                }

                if (!(b < 0 || d < 0 || b > terkep.size()-1 || d > terkep[0].size()-1)
                    && terkep[b][d] != '#') {
                        terkep[b][d] = '#';
                        ossz++;
                }
            }
        }
    }
}

void antinodes2(vector<vector<char>>& terkep, map<char, vector<pair<int,int>>> antenna, int& ossz) {
    for (auto [key, idxs]: antenna) {
        if (idxs.size() == 1) {
            continue;
        } else {
            ossz += idxs.size();
        }

        for (int i=0; i < idxs.size(); i++) {
            for (int j=i+1; j < idxs.size(); j++) {
                int x = abs(idxs[i].first - idxs[j].first);
                int y = abs(idxs[i].second - idxs[j].second);

                int s = 0, z = 0, v = 0, w = 0;
                int a=1, b=1, c=1, d=1; // a-c; b-d

                while (a >= 0 && c >= 0 && a <= terkep.size()-1 && c <= terkep[0].size()-1) {
                    if (idxs[i].first < idxs[j].first) {    // függő
                        if (s == 0) {
                            a = idxs[i].first - x;
                            s++;
                        } else {a = a - x;}
                    } else {
                        if (s == 0) {
                            a = idxs[i].first + x;
                            s++;
                        } else {a = a + x;}
                    }

                    if (idxs[i].second < idxs[j].second) {  // vízsz
                        if (z == 0) {
                            c = idxs[i].second - y;
                            z++;
                        } else {c = c - y;}

                    } else {
                        if (z == 0) {
                            c = idxs[i].second + y;
                            z++;
                        } else {c = c + y;}
                    }

                    if (!(a < 0 || c < 0 || a > terkep.size()-1 || c > terkep[0].size()-1)
                    && terkep[a][c] == '.') {
                        terkep[a][c] = '#';
                        ossz++;
                    }
                }

                while (b >= 0 && d >= 0 && b <= terkep.size()-1 && d <= terkep[0].size()-1) {
                    if (idxs[i].first < idxs[j].first) {    // függő
                        if (v == 0) {
                            b = idxs[j].first + x;
                            v++;
                        } else {b = b + x;}
                    } else {
                        if (v == 0) {
                            b = idxs[j].first - x;
                            v++;
                        } else {b = b - x;}
                    }

                    if (idxs[i].second < idxs[j].second) {  // vízsz
                        if (w == 0) {
                            d = idxs[j].second + y;
                            w++;
                        } else {d = d + y;}
                    } else {
                        if (w == 0) {
                            d = idxs[j].second - y;
                            w++;
                        } else {d = d - y;}
                    }

                    if (!(b < 0 || d < 0 || b > terkep.size()-1 || d > terkep[0].size()-1)
                        && terkep[b][d] == '.') {
                        terkep[b][d] = '#';
                        ossz++;
                    }
                }
            }
        }
    }
}

void rajz(const vector<vector<char>> &terkep) {
    for (int i = 0; i < terkep.size(); i++) {
        for (int j = 0; j < terkep[i].size(); j++) {
            cout << terkep[i][j];
        }
        cout << endl;
    }
}

int main(void)
{
    string filename = "C:\\Users\\heszt\\Programs\\AdventOfCode\\Day8\\day8_input.txt";   //
    ifstream input(filename);
    if (!input.is_open()) {
        cout << "Nem sikerült megnyitni a fájlt!" << endl;
        return 1;
    }

    vector<vector<char>> terkep;
    string line;
    while (getline(input, line)) {
        vector<char> row;
        char c;
        stringstream ss(line);

        while (ss >> c) {
            row.push_back(c);
        }
        terkep.push_back(row);
        row.clear();
        
    }
    input.close();

    map<char, vector<pair<int,int>>> antenna;
    bejaras(terkep,antenna);

    int ossz = 0;
    antinodes2(terkep, antenna, ossz);

    rajz(terkep);
    cout << ossz << endl;

 return 0;
}