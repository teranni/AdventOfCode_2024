#include <iostream>
#include <fstream>
#include <regex>
#include <vector>

using namespace std;

int correct(vector<pair<int, int>> order, vector<int> pages) {

    bool found = false;
    for (int i = 0; i < pages.size()-1; i++) {
        for (int j = i+1; j < pages.size(); j++) {
            for (int k = 0; k < order.size(); k++) {
                if (order[k].first == pages[j] && order[k].second == pages[i]) {
                    // return 0;
                    found = true;
                    swap(pages[i], pages[j]);
                }
            }
        }
    }

    if (found == false) {
        return 0;
    } else {
        return pages[pages.size()/2];
    }
}

void beolvas(ifstream &input, vector<pair<int,int>> &order, int &ossz) {

    string line;

    while (getline(input, line) && !line.empty()) {
        stringstream ss(line);
        int temp1, temp2;
        char c;
        pair<int,int> temp;

        while (ss >> temp1 >> c >> temp2) {
            temp.first = temp1;
            temp.second = temp2;
            order.push_back(temp);
        }
    }

    while (getline(input, line)) {
        stringstream ss(line);
        vector<int> pages;
        int tmp;
        char c;
        while (ss >> tmp) {
            pages.push_back(tmp);
            ss >> c;
        }

        ossz += correct(order, pages);
    }
}

int main() {
    string filename = R"(C:\Users\heszt\Programs\AdventOfCode\Day5\day5_input.txt)";
    ifstream input(filename);

    if (!input.is_open()) {
        cerr << "Error: Could not open the file." <<  endl;
        return 1;
    }

    vector<pair<int,int>> order;
    int ossz = 0;

    beolvas(input, order, ossz);
    input.close();

    cout << ossz << endl;

    return 0;
}
