#include <iostream>
#include <fstream>
#include <regex>

using namespace std;

void beolvas(ifstream &input, string &memory) {

    string line;

    while (getline(input, line)) {
        memory += line;
    }
}

int main() {
    string filename = R"(C:\Users\heszt\Programs\AdventOfCode\Day3\day3_input.txt)";
    ifstream input(filename);

    if (!input.is_open()) {
        cerr << "Error: Could not open the file." <<  endl;
        return 1;
    }

    string memory;

    beolvas(input, memory);
    input.close();

    regex pattern(R"(mul\((\d{1,3}),(\d{1,3})\))");

    sregex_iterator it(memory.begin(), memory.end(), pattern); // Iterator for matches
    sregex_iterator end;

    int ossz = 0;
    while (it != end) {
        smatch match = *it;
        int x = stoi(match[1]);
        int y = stoi(match[2]);
        ossz += x*y;
        ++it;
    }

    cout << ossz << endl;

    return 0;
}
