#include <iostream>
#include <fstream>
#include <string>
using namespace std;

bool invid(long long num) {
    string s = to_string(num);
    int len = s.length();
    if (len % 2 != 0) return false;
    
    int half = len / 2;
    return s.substr(0, half) == s.substr(half);
}

int main() {
    ifstream file("p2.txt");
    string line;
    long long total = 0;
    
    while (getline(file, line)) {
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