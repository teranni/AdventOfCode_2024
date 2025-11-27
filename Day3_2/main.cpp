#include <iostream>
#include <fstream>
#include <regex>
#include <vector>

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
    regex pattern1(R"(don't\(\))");  // Matches mul(x,y)
    regex pattern2(R"(do\(\))"); // Matches add(x,y)

    vector<pair<int, string>> matches;

    sregex_iterator it(memory.begin(), memory.end(), pattern);
    sregex_iterator it1(memory.begin(), memory.end(), pattern1);
    sregex_iterator it2(memory.begin(), memory.end(), pattern2);
    sregex_iterator end;

    while (it != end) {
        matches.emplace_back(it->position(), it->str());
        ++it;
    }
    while (it1 != end) {
        matches.emplace_back(it1->position(), it1->str());
        ++it1;
    }
    while (it2 != end) {
        matches.emplace_back(it2->position(), it2->str());
        ++it2;
    }

    sort(matches.begin(), matches.end());

    int ossz = 0;
    int boolean = 1;
    for (int i = 0; i < matches.size(); i++) {
        string s = matches[i].second;
        if (s == "don't()") {
            boolean = 0;
            continue;
        }
        else if (s == "do()") {
            boolean = 1;
            continue;
        }
        else if (boolean == 1) {
            size_t start = s.find('(');
            size_t comma = s.find(',');
            size_t end = s.find(')');

            string x_str = s.substr(start + 1, comma - start - 1);
            string y_str = s.substr(comma + 1, end - comma - 1);

            int x = stoi(x_str);
            int y = stoi(y_str);

            ossz += x*y;
        }
    }

    cout << ossz << endl;

    return 0;
}
