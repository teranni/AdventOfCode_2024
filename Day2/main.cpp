#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

void beolvas(ifstream &input, vector<vector<int>> &list) {

    string line;

    while (getline(input, line)) {
        stringstream ss(line);
        vector<int> temp;
        int num;

        while (ss >> num) {
            temp.push_back(num);
        }

        list.push_back(temp);
    }
}

int increase(vector<int> report) {
    int a = 0;
    for (int i = 0; i < report.size()-1; i++) {
        int kul = report[i+1]-report[i];
        if (report[i] < report[i+1] && 1 <= kul && kul <= 3) {
            a++;
        }
    }
    return a;
}

int decrease(vector<int> report) {
    int b = 0;
    for (int i = 0; i < report.size()-1; i++) {
        int kul = report[i]-report[i+1];
        if (report[i] > report[i+1] && 1 <= kul && kul <= 3) {
            b++;
        }
    }
    return b;
}

int safety(vector<int> report) {

    int n = report.size()-1;

    // increase
    int a = increase(report);
    // decrease
    int b = decrease(report);

    if (a == n || b == n) {
        return 1;
    }

    for (int i = 0; i < report.size(); i++) {
        vector<int> tmp = report;
        tmp.erase(tmp.begin()+i);

        a = increase(tmp);
        b = decrease(tmp);

        if (a == n-1 || b == n-1) {
            return 1;
        }
    }

    return 0;

}

int main() {
    string filename = R"(C:\Users\heszt\Programs\AdventOfCode\Day2\day2_input.txt)";
    ifstream input(filename);

    if (!input.is_open()) {
        cerr << "Error: Could not open the file." <<  endl;
        return 1;
    }

    vector<vector<int>> list;

    beolvas(input, list);
    input.close();

    int ossz = 0;

    for (int i = 0; i < list.size(); i++) {
        ossz += safety(list[i]);
    }

    cout << ossz << endl;

    return 0;
}
