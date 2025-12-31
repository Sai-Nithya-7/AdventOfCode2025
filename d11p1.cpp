#include <iostream>
#include <fstream>
#include <string>

using namespace std;

#define MAXD 2000
#define MAXC 200

struct Device {
    string name;
    string ops[MAXC];
    int opc;
    Device() : name(""), opc(0) {}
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

int findDev(const string& name) {
    for (int i = 0; i < devc; i++) {
        if (dev[i].name == name) return i;
    }
    return -1;
}

int ensureDev(const string &name) {
    string t = trim(name);
    if (!t.empty() && t.back() == '\r') t.pop_back();
    int idx = findDev(t);
    if (idx != -1) return idx;
    dev[devc].name = t;
    dev[devc].opc = 0;
    return devc++;
}

long long dp[MAXD];
bool seen[MAXD];

long long countPaths(int curr, int tgt) {
    if (curr == tgt) return 1;
    if (seen[curr]) return dp[curr];
    seen[curr] = true;
    long long total = 0;
    for (int i = 0; i < dev[curr].opc; i++) {
        string child = dev[curr].ops[i];
        int neib = findDev(child);
        if (neib != -1) total += countPaths(neib, tgt);
    }
    dp[curr] = total;
    return total;
}

int main() {
    ifstream file("p11.txt");
    string line;

    while (getline(file, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;

        int sep = line.find(':');
        if (sep == string::npos) continue;

        string left = trim(line.substr(0, sep));
        if (!left.empty() && left.back() == '\r') left.pop_back();

        int leftIdx = ensureDev(left);

        int pos = sep + 1;
        while (pos < (int)line.length()) {
            while (pos < (int)line.length() && isspace((unsigned char)line[pos])) pos++;
            if (pos >= (int)line.length()) break;
            int start = pos;
            while (pos < (int)line.length() && !isspace((unsigned char)line[pos])) pos++;
            string token = line.substr(start, pos - start);
            token = trim(token);
            if (!token.empty() && token.back() == '\r') token.pop_back();
            if (token.empty()) continue;

            ensureDev(token);

            if (dev[leftIdx].opc < MAXC)
                dev[leftIdx].ops[dev[leftIdx].opc++] = token;
        }
    }
    file.close();

    int sind = findDev("svr");
    int eind = findDev("out");

    long long result = countPaths(sind, eind);
    cout << result << endl;
    return 0;
}