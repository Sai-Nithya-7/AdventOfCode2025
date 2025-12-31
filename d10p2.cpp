#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

map<vector<long long>, long long> mem;

vector<int> ptrns(const vector<int>& pars, const vector<vector<int>>& btns) {
    int n = pars.size(), m = btns.size();
    vector<int> valid;
    
    for (int mask = 0; mask < (1 << m); mask++) {
        vector<int> state(n, 0);
        
        for (int i = 0; i < m; i++)
            if (mask & (1 << i))
                for (int light : btns[i])
                    if (light < n)
                        state[light] ^= 1;
        
        bool ok = true;
        for (int i = 0; i < n; i++)
            if (state[i] != pars[i]) {
                ok = false;
                break;
            }
        
        if (ok) valid.push_back(mask);
    }
    
    return valid;
}

long long solve(vector<long long> tgt, const vector<vector<int>>& btns) {
    bool all_zero = true;
    for (long long t : tgt) {
        if (t < 0) return 1e18;
        if (t != 0) all_zero = false;
    }
    if (all_zero) return 0;
    
    if (mem.count(tgt)) return mem[tgt];
    
    vector<int> par(tgt.size());
    for (int i = 0; i < tgt.size(); i++)
        par[i] = tgt[i] % 2;
    
    vector<int> patterns = ptrns(par, btns);
    if (patterns.empty()) return mem[tgt] = 1e18;
    
    long long res = 1e18;
    
    for (int mask : patterns) {
        vector<long long> new_tgt = tgt;
        
        for (int i = 0; i < btns.size(); i++)
            if (mask & (1 << i))
                for (int idx : btns[i])
                    if (idx < new_tgt.size())
                        new_tgt[idx]--;
        
        bool valid = true;
        for (long long t : new_tgt)
            if (t < 0 || t % 2 != 0) {
                valid = false;
                break;
            }
        
        if (!valid) continue;
        
        for (long long& t : new_tgt) t /= 2;
        
        res = min(res, solve(new_tgt, btns) + __builtin_popcount(mask));
    }
    
    return mem[tgt] = res;
}

int main() {
    ifstream fin("p10.txt");
    string line;
    long long total = 0;
    
    while (getline(fin, line)) {
        mem.clear();
        
        size_t bs = line.find('{'), be = line.find('}');
        string ts = line.substr(bs + 1, be - bs - 1);
        
        vector<long long> tgt;
        string num = "";
        for (char c : ts + ",") {
            if (c >= '0' && c <= '9')
                num += c;
            else if (!num.empty()) {
                tgt.push_back(stoll(num));
                num = "";
            }
        }
        
        vector<vector<int>> btns;
        for (size_t i = 0; i < line.size(); i++) {
            if (line[i] == '(') {
                vector<int> btn;
                num = "";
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