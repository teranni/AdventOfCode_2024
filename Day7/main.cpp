#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <set>

using namespace std;

long long kiertekeles(vector<long long> bridge) {
    long long sum = bridge[0];

    /*
    int sum2 = 0;
    for (int i = 1; i < bridge.size(); i++) {
        sum2 += bridge[i];
    }
    if (sum < sum2) {
        return 0;
    } else if (sum == sum2) {
        return sum;
    }

    int sum3 = 0;
    for (int i = 1; i < bridge.size(); i++) {
        if (i == 1) {sum3 += bridge[i];}
        else {sum3 = sum3 * bridge[i];}
    }
    if (sum > sum3) {
        return 0;
    } else if (sum == sum3) {
        return sum;
    }*/

    // 1 2 4 8 16 32 64 > 2^(n-1)
    vector<long long> sor;
    vector<long long> uj;
    sor.push_back(bridge[1]);
    for (int i = 2; i < bridge.size(); i++) { // operátorok száma: size()-2
        for (int j = 0; j < sor.size(); j++) {
            uj.push_back(sor[j] + bridge[i]);
            uj.push_back(sor[j] * bridge[i]);
            if (bridge[i] >= 100) {
                uj.push_back(sor[j]*1000 + bridge[i]);
            } else if (bridge[i] >= 10) {
                uj.push_back(sor[j]*100 + bridge[i]);
            } else {uj.push_back(sor[j]*10 + bridge[i]);}
        }
        sor = uj;
        uj.clear();
    }

    for (int i = 0; i < sor.size(); i++) {
        if (sor[i] == sum) {
            sor.clear();
            // cout << sum << endl;
            return sum;
        }
    }

    return 0;
}

void beolvas(ifstream &input, long long &ossz) {

    string line;
    vector<long long> bridge;

    while (getline(input, line)) {
        long long num;

        size_t pos = line.find(':');
        line.replace(pos, 1, "");

        stringstream ss(line);
        while (ss >> num) {
            bridge.push_back(num);
        }

        ossz += kiertekeles(bridge);

        bridge.clear();
    }
}

int main() {
    string filename = R"(C:\Users\heszt\Programs\AdventOfCode\Day7\day7_input.txt)";
    ifstream input(filename);

    if (!input.is_open()) {
        cerr << "Error: Could not open the file." <<  endl;
        return 1;
    }

    long long ossz = 0;
    beolvas(input, ossz);
    input.close();

    cout << ossz << endl;

    return 0;
}