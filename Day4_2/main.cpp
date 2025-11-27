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
    for (int i = 1; i < puzzle.size()-1; i++) {
        for (int j = 1; j < puzzle[0].size()-1; j++) {
            if (puzzle[i][j] == 'A') {

                char a = puzzle[i-1][j-1];
                char b = puzzle[i+1][j+1];
                char c = puzzle[i-1][j+1];
                char d = puzzle[i+1][j-1];

                if ((a == 'M' && b == 'S' || a == 'S' && b == 'M' ) &&
                    (c == 'M' && d == 'S' || c == 'S' && d == 'M' )) {
                    ossz++;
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
