#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

int main() {
    ifstream fin("p6.txt");
    vector<string> lines;
    string line;

    while (getline(fin, line)) lines.push_back(line);
    if (lines.empty()) return 0;

    long long total = 0;

    size_t rows = lines.size() - 1;
    size_t cols = lines[0].size();

    size_t c = 0;
    while (c < cols) {

        while (c < cols) {
            bool empty = true;
            for (auto &l : lines)
                if (c < l.size() && l[c] != ' ') empty = false;
            if (!empty) break;
            c++;
        }
        if (c >= cols) break;

        size_t start = c;
        while (c < cols) {
            bool empty = true;
            for (auto &l : lines)
                if (c < l.size() && l[c] != ' ') empty = false;
            if (empty) break;
            c++;
        }
        size_t end = c;

        vector<long long> nums;
        for (size_t r = 0; r < rows; r++) {
            string s = lines[r].substr(start, end - start);
            s.erase(0, s.find_first_not_of(' '));
            s.erase(s.find_last_not_of(' ') + 1);
            if (!s.empty()) nums.push_back(stoll(s));
        }

        char op = '+';
        for (size_t i = start; i < end; i++)
            if (lines.back()[i] != ' ') { op = lines.back()[i]; break; }

        long long ans = nums[0];
        for (size_t i = 1; i < nums.size(); i++) {
            if (op == '+') ans += nums[i];
            else if (op == '-') ans -= nums[i];
            else if (op == '*') ans *= nums[i];
            else if (op == '/') ans /= nums[i];
        }
        total += ans;
    }
    cout << total << endl;
    return 0;
}