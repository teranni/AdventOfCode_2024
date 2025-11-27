#include <iostream>
#include <fstream>
#include <regex>
#include <vector>

using namespace std;

void beolvas(ifstream &input, vector<vector<char>> &puzzle) {

    string line;

    while (getline(input, line)) {
        stringstream ss(line);
        vector<char> temp;
        char c;

        while (ss >> c) {
            temp.push_back(c);
        }

        puzzle.push_back(temp);
    }
}

void xmas(vector<vector<char>> puzzle, int &ossz) {
    for (int i = 0; i < puzzle.size(); i++) {
        for (int j = 0; j < puzzle[0].size(); j++) {
            if (puzzle[i][j] == 'X') {

                for (int k = -1; k <= 1; k++) {  // függő
                    if (i+3*k < 0 || i+3*k > puzzle.size()-1) {
                        continue;
                    }
                    for (int l = -1; l <= 1; l++) { // vízsz
                        if (j+3*l < 0 || j+3*l > puzzle.size()-1) {
                            continue;
                        }

                        if (puzzle[i+k][j+l] == 'M' &&
                            puzzle[i+2*k][j+2*l] == 'A' &&
                            puzzle[i+3*k][j+3*l] == 'S') {

                            ossz++;
                        }
                    }
                }

            }
        }
    }
}

int main() {
    string filename = R"(C:\Users\heszt\Programs\AdventOfCode\Day4\day4_input.txt)";
    ifstream input(filename);

    if (!input.is_open()) {
        cerr << "Error: Could not open the file." <<  endl;
        return 1;
    }

    vector<vector<char>> puzzle;

    beolvas(input, puzzle);
    input.close();

    int ossz = 0;
    xmas(puzzle, ossz);




    cout << ossz << endl;

    return 0;
}
