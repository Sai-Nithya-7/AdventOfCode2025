#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

int solve(const string& tgt, const vector<vector<int>>& btns) {
    int n = tgt.size(), m = btns.size(), min_presses = 1e9;
    
    for (int mask = 0; mask < (1 << m); mask++) {
        vector<int> state(n, 0);
        int presses = __builtin_popcount(mask);
        
        for (int i = 0; i < m; i++)
            if (mask & (1 << i))
                for (int light : btns[i])
                    state[light] ^= 1;
        
        bool ok = true;
        for (int i = 0; i < n; i++)
            if (state[i] != (tgt[i] == '#')) {
                ok = false;
                break;
            }
        
        if (ok) min_presses = min(min_presses, presses);
    }
    
    return min_presses;
}

int main() {
    ifstream fin("p10.txt");
    string line;
    int total = 0;
    
    while (getline(fin, line)) {
        string tgt = line.substr(line.find('[') + 1, line.find(']') - line.find('[') - 1);
        vector<vector<int>> btns;
        
        for (size_t i = 0; i < line.size(); i++) {
            if (line[i] == '(') {
                vector<int> btn;
                string num = "";
                for (i++; line[i] != ')'; i++) {
                    if (line[i] >= '0' && line[i] <= '9') 
                        num += line[i];
                    else if (!num.empty()) {
                        btn.push_back(stoi(num));
                        num = "";
                    }
                }
                if (!num.empty()) btn.push_back(stoi(num));
                btns.push_back(btn);
            }
        }
        
        total += solve(tgt, btns);
    }
    
    cout << total << endl;
}