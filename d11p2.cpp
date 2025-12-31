#include <iostream>
#include <fstream>
#include <string>

using namespace std;

#define MAXD 5000
#define MAXC 1000

struct Device {
    string name;
    string ops[MAXC];
    int opc;
    Device(): name(""), opc(0) {}
};

Device dev[MAXD];
int devc = 0;

static inline string trim(const string &s) {
    int i = 0, j = (int)s.size() - 1;
    while (i <= j && isspace((unsigned char)s[i])) i++;
    while (j >= i && isspace((unsigned char)s[j])) j--;
    if (i > j) return "";
    return s.substr(i, j - i + 1);
}

int findDev(const string &name) {
    for (int i = 0; i < devc; ++i) if (dev[i].name == name) return i;
    return -1;
}

int ensureDev(const string &raw) {
    string s = trim(raw);
    if (!s.empty() && s.back() == '\r') s.pop_back();
    int id = findDev(s);
    if (id != -1) return id;
    dev[devc].name = s;
    dev[devc].opc = 0;
    return devc++;
}

long long dp[MAXD][4];
bool seen[MAXD][4];

long long dfs(int u, int tgt, int mask) {
    if (dev[u].name == "dac") mask |= 1;
    if (dev[u].name == "fft") mask |= 2;
    if (u == tgt) {
        return (mask == 3) ? 1 : 0;
    }
    if (seen[u][mask]) return dp[u][mask];
    seen[u][mask] = true;
    long long total = 0;
    for (int i = 0; i < dev[u].opc; ++i) {
        int v = findDev(dev[u].ops[i]);
        if (v != -1) total += dfs(v, tgt, mask);
    }
    dp[u][mask] = total;
    return total;
}

int main() {
    ifstream fin("p11.txt");

    string line;
    while (getline(fin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;
        int sep = line.find(':');
        if (sep == (int)string::npos) continue;
        string left = trim(line.substr(0, sep));
        if (!left.empty() && left.back() == '\r') left.pop_back();
        int L = ensureDev(left);

        int pos = sep + 1;
        while (pos < (int)line.size()) {
            while (pos < (int)line.size() && isspace((unsigned char)line[pos])) pos++;
            if (pos >= (int)line.size()) break;
            int start = pos;
            while (pos < (int)line.size() && !isspace((unsigned char)line[pos])) pos++;
            string tok = line.substr(start, pos - start);
            tok = trim(tok);
            if (!tok.empty() && tok.back() == '\r') tok.pop_back();
            if (tok.empty()) continue;
            ensureDev(tok); // create node if only seen as target
            if (dev[L].opc < MAXC) dev[L].ops[dev[L].opc++] = tok;
        }
    }
    fin.close();

    int s = findDev("svr"); 
    int t = findDev("out");
    long long result = dfs(s, t, 0);
    cout << result << endl;
    return 0;
}