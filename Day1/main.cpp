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

int minimum(vector<int> &lista) {
    int a = 0;

    for (int i = 0; i < lista.size(); i++) {
        if (lista[i] < lista[a]) {
            a = i;
        }
    }
    int b = lista[a];
    lista.erase(lista.begin() + a);

    return b;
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

    int dist = 0;

    while (!list1.empty()) {
        int elso = minimum(list1);
        int masodik = minimum(list2);

        dist += abs(elso-masodik);
    }

    cout << dist << endl;

    return 0;
}
