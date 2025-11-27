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
    string filename = "day1_input.txt";
    ifstream listak;
    listak.open(filename);

    if (!listak.is_open()) {
        cerr << "Error: Could not open the file." <<  endl;
        return 1;
    }

    vector<int> list1;
    vector<int> list2;

    beolvas(listak, list1, list2);

    listak.close();

    cout << "List 1: ";
    for (int num : list1) {
        cout << num << " ";
    }
    cout << endl;


    return 0;
}
