#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

string max12(string bank) {
    int n = bank.length();
    int nD = 12;
    string result = "";
    int start = 0;
    
    while (nD > 0) {
        int rem = n - start;
        int la = rem - nD + 1;

        char maxD = bank[start];
        int maxPos = start;
        
        for (int i = start; i < start + la; i++) {
            if (bank[i] > maxD) {
                maxD = bank[i];
                maxPos = i;
            }
        }

        result += maxD;
        start = maxPos + 1;
        nD--;
    }
    
    return result;
}

int main() {
    string bank;
    ifstream MyReadFile("p3.txt");

    long long sumJ = 0;

    while (getline(MyReadFile, bank)) {
        string largest12 = max12(bank);
        long long joltage = stoll(largest12);
        
        sumJ += joltage;
    }
    
    cout << sumJ << endl;
    return 0;    
}
