#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    ifstream fin("p9.txt");

    vector<pair<int,int>> pts;
    string line;

    while (getline(fin, line)) {
        line.erase(remove_if(line.begin(), line.end(), ::isspace), line.end());
        if (line.empty()) continue;

        int comma = line.find(',');
        if (comma == string::npos) continue;

        int x = stoi(line.substr(0, comma));
        int y = stoi(line.substr(comma + 1));

        pts.push_back({x, y});
    }

    fin.close();

    int n = pts.size();
    if (n == 0) {
        cout << 0 << "\n";
        return 0;
    }

    long long best = 0;

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int x1 = pts[i].first,  y1 = pts[i].second;
            int x2 = pts[j].first,  y2 = pts[j].second;

            long long width  = llabs(x2 - x1) + 1;
            long long height = llabs(y2 - y1) + 1;
            long long area   = width * height;

            if (area > best) best = area;
        }
    }

    if (n == 1) best = 1;

    cout << best << "\n";
    return 0;
}