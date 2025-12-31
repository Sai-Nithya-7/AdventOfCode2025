#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct Range {
    long long lo;
    long long hi;
};

int main() {
    vector<Range> ranges;
    ifstream fin("p5_1.txt");
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        int p = line.find('-');
        long long a = stoll(line.substr(0, p));
        long long b = stoll(line.substr(p + 1));
        ranges.push_back({a, b});
    }
    fin.close();

    if (ranges.empty()) return 0;

    sort(ranges.begin(), ranges.end(), [](const Range &A, const Range &B){
        return A.lo < B.lo;
    });
    size_t write = 0;
    long long curL = ranges[0].lo;
    long long curH = ranges[0].hi;

    for (size_t i = 1; i < ranges.size(); ++i) {
        if (ranges[i].lo > curH + 1) {
            ranges[write].lo = curL;
            ranges[write].hi = curH;
            ++write;
            curL = ranges[i].lo;
            curH = ranges[i].hi;
        } 
        else {
            if (ranges[i].hi > curH) curH = ranges[i].hi;
        }
    }
    ranges[write].lo = curL;
    ranges[write].hi = curH;
    ++write;

    long long fresh = 0;
    ifstream fin2("p5_2.txt");
    long long id;
    while (fin2 >> id) {
        int L = 0;
        int R = (int)write - 1;
        while (L <= R) {
            int mid = (L + R) >> 1;
            if (ranges[mid].lo <= id && id <= ranges[mid].hi) {
                fresh += 1;
                break;
            } 
            else if (id < ranges[mid].lo) {
                R = mid - 1;
            } 
            else {
                L = mid + 1;
            }
        }
    }
    fin2.close();
    cout << fresh << endl;
    return 0;
}