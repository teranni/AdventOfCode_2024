#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

void beolvas(ifstream &listak, vector<int> &list1, vector<int> &list2) {

    string line;

    while (getline(listak, line)) {
        stringstream ss(line);
        int elso, masodik;

        if (ss >> elso >> masodik) {
            list1.push_back(elso);
            list2.push_back(masodik);
        }
    }
}



int main() {
    string filename = "C:\\Users\\heszt\\Programs\\AdventOfCode\\Day1\\day1_input.txt";
    ifstream listak(filename);

    if (!listak.is_open()) {
        cerr << "Error: Could not open the file." <<  endl;
        return 1;
    }

    vector<int> list1;
    vector<int> list2;

    beolvas(listak, list1, list2);
    listak.close();

    int ossz = 0;

    for (int i = 0; i < list1.size(); i++) {
        int a = list1[i];
        int b = 0;

        for (int j = 0; j < list2.size(); j++) {
            if (a == list2[j]) {
                b++;
            }
        }

        ossz += a*b;
    }

    cout << ossz << endl;

    return 0;
}
