#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    string range;
    long long fresh = 0;
    ifstream fin("p5_1.txt");

    long long lows[10000];
    long long highs[10000];
    int count = 0;

    while (getline(fin, range)) {
        int pos = range.find('-');

        lows[count] = stoll(range.substr(0, pos));
        highs[count]   = stoll(range.substr(pos + 1));
        count++ ;  
    }

    for (int i = 0; i < count; i++) {
        for (int j = i+1; j<count; j++) {
            if (lows[j] < lows[i]) {
                swap(lows[i], lows[j]);
                swap(highs[i], highs[j]);
            }
        }
    }

    long long start = lows[0];
    long long end = highs[0];

    for (int r = 1; r < count; r++) {
        if (lows[r] > end + 1) {
            fresh += (end - start) + 1;
            start = lows[r];
            end = highs[r];
        }
        else {
        end = max(end, highs[r]);
        }
    }
    fresh += (end - start) + 1;
    
    cout << fresh;
    return 0;
}