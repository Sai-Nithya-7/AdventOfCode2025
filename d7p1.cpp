#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

int main() {
    ifstream fin("p7.txt");

    vector<string> grid;
    string line;
    size_t maxC = 0;
    while (getline(fin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        grid.push_back(line);
        if (line.size() > maxC) maxC = line.size();
    }
    if (grid.empty()) return 0;

    int R = (int)grid.size();
    int Srow = -1, Scol = -1;
    for (int r = 0; r < R && Srow == -1; ++r)
        for (int c = 0; c < (int)grid[r].size(); ++c)
            if (grid[r][c] == 'S') { Srow = r; Scol = c; break; }
    if (Srow == -1) return 0;

    vector<char> active(maxC, 0), next(maxC, 0);
    if (Srow + 1 < R) active[Scol] = 1;

    long long splits = 0;
    for (int r = Srow + 1; r < R; ++r) {
        fill(next.begin(), next.end(), 0);
        for (size_t c = 0; c < maxC; ++c) {
            if (!active[c]) continue;
            if (c >= grid[r].size()) continue;
            if (grid[r][c] == '^') {
                ++splits;
                if (c > 0) next[c-1] = 1;
                if (c + 1 < maxC) next[c+1] = 1;
            } else {
                next[c] = 1;
            }
        }
        active.swap(next);
    }

    cout << splits << '\n';
    return 0;
}