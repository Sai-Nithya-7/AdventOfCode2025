#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

int main() {
    ifstream in("p7.txt");

    vector<string> grid;
    string line;
    size_t maxC = 0;
    while (getline(in, line)) {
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

    vector<unsigned long long> curr(maxC, 0), next(maxC, 0);
    if (Srow + 1 < R) curr[Scol] = 1;

    unsigned long long tlines = 0;
    for (int r = Srow + 1; r < R; ++r) {
        fill(next.begin(), next.end(), 0);
        for (size_t c = 0; c < maxC; ++c) {
            unsigned long long ways = curr[c];
            if (ways == 0) continue;

            if (c >= grid[r].size()) {
                tlines += ways;
                continue;
            }

            char ch = grid[r][c];
            int nr = r+1;

            if (ch == '^') {
                if (nr >= R) {
                    tlines += 2*ways;
                    continue;
                }

                if (c > 0) {
                    if ((size_t)(c - 1) < grid[nr].size()) next[c - 1] += ways;
                    else tlines += ways;
                }
                else tlines += ways;

                if ((size_t)(c + 1) < grid[nr].size()) next[c + 1] += ways;
                    else tlines += ways;
            }
            else {
                if (nr >= R) tlines += ways;
                else {
                    if ((size_t)c < grid[nr].size()) next[c] += ways;
                    else tlines += ways;
                }
            }
        }
        curr.swap(next);
    }

    for (size_t t = 0; t < maxC; ++t) tlines += curr[t];
    cout << tlines << endl;
    return 0;
}