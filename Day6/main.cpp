#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

void beolvas(ifstream &input, vector<vector<char>> &map, int &i, int &j) {

    string line;

    while (getline(input, line)) {
        stringstream ss(line);
        vector<char> temp;
        char c;

        while (ss >> c) {
            if (c == '^') {
                j = temp.size();
                i = map.size();
            }
            temp.push_back(c);
        }

        map.push_back(temp);
    }
}



void bejaras(vector<vector<char>> &map, int i, int j) {

    bool vege = false;
    while (!vege) {
        cout << map[i][j] << endl;
        if (map[i][j] == '^' && i-1 != -1) {
            if (map[i - 1][j] == '.' || map[i - 1][j] == 'X') {

                map[i][j] = 'X';
                map[i - 1][j] = '^';
                i = i - 1;
            } else if (map[i - 1][j] == '#') {
                map[i][j] = '>';
            }
        } else if (map[i][j] == '>' && j+1 != map[i].size()) {
            if (map[i][j+1] == '.' || map[i][j+1] == 'X') {
                map[i][j] = 'X';
                map[i][j+1] = '>';
                j = j+1;
            } else if (map[i][j+1] == '#') {
                map[i][j] = 'v';
            }
        } else if (map[i][j] == 'v' && i+1 != map.size()) {
            if (map[i+1][j] == '.' || map[i+1][j] == 'X') {
                map[i][j] = 'X';
                map[i+1][j] = 'v';
                i = i+1;
            } else if (map[i+1][j] == '#') {
                map[i][j] = '<';
            }
        } else if (map[i][j] == '<' && j-1 != -1) {
            if (map[i][j-1] == '.' || map[i][j-1] == 'X') {
                map[i][j] = 'X';
                map[i][j-1] = '<';
                j = j-1;
            } else if (map[i][j-1] == '#') {
                map[i][j] = '^';
            }
        } else {
            map[i][j] = 'X';
            vege = true;
        }
    }
}

int szamol(vector<vector<char>> map, int &ossz) {
    for (int i = 0; i < map.size(); i++) {
        for (int j = 0; j < map[i].size(); j++) {
            if (map[i][j] == 'X') {ossz++;}
        }
    }
    return ossz;
}

int main() {
    string filename = R"(C:\Users\heszt\Programs\AdventOfCode\Day6\day6_input.txt)";
    ifstream input(filename);

    if (!input.is_open()) {
        cerr << "Error: Could not open the file." <<  endl;
        return 1;
    }

    vector<vector<char>> map;

    int i, j;
    beolvas(input, map, i, j);
    input.close();

    int ossz = 0;

    bejaras(map, i, j);
    ossz = szamol(map, ossz);

    cout << ossz << endl;

    return 0;
}
