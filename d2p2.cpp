#include <iostream>
#include <fstream>
#include <string>
using namespace std;

bool invid(long long num) {
    string s = to_string(num);
    int len = s.length();
    
    for (int plen = 1; plen <= len / 2; plen++) {
        if (len % plen != 0) continue;
        
        string ptrn = s.substr(0, plen);
        bool valid = true;
        
        for (int i = 0; i < len; i += plen) {
            if (s.substr(i, plen) != ptrn) {
                valid = false;
                break;
            }
        }
        
        if (valid) return true;
    }
    
    return false;
}

int main() {
    ifstream fin("p2.txt");
    string line;
    long long total = 0;
    
    while (getline(fin, line)) {
        long long start = stoll(line.substr(0, line.find('-')));
        long long end = stoll(line.substr(line.find('-') + 1));
        
        for (long long i = start; i <= end; i++) {
            if (invid(i)) {
                total += i;
            }
        }
    }
    
    cout << total << endl;
    return 0;
}