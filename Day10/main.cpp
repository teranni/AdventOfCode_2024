#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

void beolvas(ifstream &input, vector<vector<int>> &terkep, vector<pair<int, int>> &zero) {
    string line;
    while (getline(input, line)) {
        stringstream ss(line);
        vector<int> temp;
        char c;

        while (ss >> c) {
            int d = c - '0';
            if (d == 0) {
                pair<int,int> a(terkep.size(), temp.size());
                zero.push_back(a);
            }
            temp.push_back(d);
        }
        terkep.push_back(temp);
    }
}

void validity(vector<vector<int>> terkep, vector<pair<int, int>> &zero) {
    for (int k = 0; k < zero.size(); k++) {
        int i = zero[k].first;
        int j = zero[k].second;
        bool valid = false;
        if ((i-1 >= 0 && terkep[i-1][j] == 1) || (i+1 < terkep.size() && terkep[i+1][j] == 1) || (j-1 >= 0 && terkep[i][j-1] == 1) || (j+1 < terkep[0].size() && terkep[i][j+1] == 1)) {
            valid = true;
        }

        if (!valid) {
            zero.erase(zero.begin() + k);
        }
    }
}

void path(vector<vector<int>> terkep, vector<pair<int, int>> zero, int val, int &ossz, vector<pair<int, int>> &nine) {
    for (int k = 0; k < zero.size(); k++) {
        vector<pair<int, int>> one_step;
        int i = zero[k].first;
        int j = zero[k].second;

        if (i-1 >= 0 && terkep[i-1][j] == val+1) {
            pair<int,int> a(i-1, j);
            one_step.push_back(a);
        }

        if (i+1 < terkep.size() && terkep[i+1][j] == val+1) {
            pair<int,int> a(i+1, j);
            one_step.push_back(a);
        }

        if (j-1 >= 0 && terkep[i][j-1] == val+1) {
            pair<int,int> a(i, j-1);
            one_step.push_back(a);
        }

        if (j+1 < terkep[0].size() && terkep[i][j+1] == val+1) {
            pair<int,int> a(i, j+1);
            one_step.push_back(a);
        }

        if (val+1 < 9) {
            path(terkep, one_step, val+1, ossz, nine);
        } else {
            int diff = 0;
            while (one_step.size() > 0) {
                bool van = false;
                for (int k = 0; k < nine.size(); k++) {
                    if (nine[k].first == one_step[one_step.size()-1].first &&
                        nine[k].second == one_step[one_step.size()-1].second) {
                        van = true;
                    }
                }
                if (!van) {
                    nine.push_back(one_step.back());
                    diff++;
                }
                one_step.erase(one_step.begin() + one_step.size()-1);
            }
            ossz += diff;
        }
        if (val == 0) {
            nine.clear();
        }
    }
}

int main() {
    string filename = R"(C:\Users\heszt\Programs\AdventOfCode\Day10\day10_input.txt)"; // day10_input
    ifstream input(filename);

    if (!input.is_open()) {
        cerr << "Error: Could not open the file." <<  endl;
        return 1;
    }

    vector<vector<int>> terkep;
    vector<pair<int, int>> zero;
    beolvas(input, terkep, zero);
    input.close();

    validity(terkep, zero);

    int ossz = 0;
    vector<pair<int, int>> nine;
    path(terkep, zero, 0, ossz, nine);

    cout << ossz << endl;

    return 0;
}
