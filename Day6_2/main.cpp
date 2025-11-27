#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <set>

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

int bejaras(vector<vector<char>> &map, int i, int j) {

    bool fordul = false;
    bool vege = false;
    while (!vege) {
        // cout << map[i][j] << endl;
        if (map[i][j] == '^' && i-1 != -1) {
            if (i-2 != -1 && map[i - 1][j] == '+' && map[i - 2][j] == '#') {
                return 1;
            }
            if (map[i - 1][j] == '#') {
                map[i][j] = '>';
                fordul = true;
            } else {
                if (fordul == true) {
                    map[i][j] = '+';
                    fordul = false;
                } else {
                    map[i][j] = '|';}
                map[i - 1][j] = '^';
                i = i - 1;
            }
        } else if (map[i][j] == '>' && j+1 != map[i].size()) {
            if (j+2 != map[i].size() && map[i][j+1] == '+' && map[i][j+2] == '#') {
                return 1;
            }
            if (map[i][j+1] == '#') {
                map[i][j] = 'v';
                fordul = true;
            } else {
                if (fordul == true) {
                    map[i][j] = '+';
                    fordul = false;
                } else {
                    map[i][j] = '-';}
                map[i][j+1] = '>';
                j = j+1;
            }
        } else if (map[i][j] == 'v' && i+1 != map.size()) {
            if (i+2 != map.size() && map[i+1][j] == '+' && map[i+2][j] == '#') {
                return 1;
            }
            if (map[i+1][j] == '#') {
                map[i][j] = '<';
                fordul = true;
            } else {
                if (fordul == true) {
                    map[i][j] = '+';
                    fordul = false;
                } else {
                    map[i][j] = '|';}
                map[i+1][j] = 'v';
                i = i+1;
            }
        } else if (map[i][j] == '<' && j-1 != -1) {
            if (j-2 != -1 && map[i][j-1] == '+' && map[i][j-2] == '#') {
                return 1;
            }
            if (map[i][j-1] == '#') {
                map[i][j] = '^';
                fordul = true;
            } else {
                if (fordul == true) {
                    map[i][j] = '+';
                    fordul = false;
                } else {
                    map[i][j] = '-';}
                map[i][j-1] = '<';
                j = j-1;
            }

        } else {
            map[i][j] = 'X';
            vege = true;
            return 0;
        }
    }
}

void rajz(vector<vector<char>> map) {
    for (int i = 0; i < map.size(); i++) {
        for (int j = 0; j < map[i].size(); j++) {
            cout << map[i][j];
        }
        cout << endl;
    }
    cout << endl;
    cout << endl;
}

void dist(vector<vector<char>> map, vector<vector<int>> &hor_dist) {
    vector<int> tmp;
    int ossz = 0;
    for (int i = 0; i < map.size(); i++) {
        tmp.push_back(0);
        for (int j = 0; j < map[i].size(); j++) {
            if (map[i][j] == '+') {
                tmp.push_back(j);
                ossz++;
                // cout << j << ' ';
            }
        }
        hor_dist.push_back(tmp);
        // cout << endl;
        tmp.clear();
    }
    // cout << ossz << endl;
}

int keres(vector<vector<int>> &hor_dist) {
    int ossz = 0;

    bool paros;
    for (int i = 0; i < hor_dist.size()-1; i++) {
        if (hor_dist[i].size() == 1) {continue;}
        for (int j = 1; j < hor_dist[i].size(); j++) {
            if (j%2 == 0) {paros = true;} else {paros = false;}

            for (int k = i+1; k < hor_dist.size(); k++) {
                if (hor_dist[k].size() == 1) {continue;}
                for (int l = 1; l < hor_dist[k].size(); l++) {
                    // cout << hor_dist[k].size() << endl;
                    if (hor_dist[i][j] == hor_dist[k][l] && ((paros == true && l%2 == 0) || (paros == false && l%2 == 1))) {
                        cout << hor_dist[i][j] << ' ' << hor_dist[k][l] << endl;
                        ossz++;
                    }
                }
            }
        }
    }

    return 0;
}

int kimegy(vector<vector<char>> map) {
    for (int i = 0; i < map[0].size(); i++) {
        if (map[0][i] == 'X') {
            return 0;
        }
        if (map[map.size()-1][i] == 'X') {
            return 0;
        }
    }
    for (int i = 0; i < map.size(); i++) {
        if (map[i][0] == 'X') {
            return 0;
        }
        if (map[i][map[0].size()-1] == 'X') {
            return 0;
        }
    }
    return 1;
}


int main() {
    string filename = R"(C:\Users\heszt\Programs\AdventOfCode\Day6_2\day6_input.txt)";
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

    // bejaras(map, i, j);
    // rajz(map);

    // vector<vector<int>> hor_dist;
    // dist(map, hor_dist);

    // int ossz = keres(hor_dist);

    for (int a = 0; a < map.size(); a++) {
        for (int b = 0; b < map[a].size(); b++) {
            vector<vector<char>> map2 = map;
            if (map2[a][b] != '^' && map2[a][b] != '#') {
                map2[a][b] = '#';
                ossz += bejaras(map2, i, j);
                // rajz(map2);
            }
        }
    }

    cout << ossz << endl;

    return 0;
}
