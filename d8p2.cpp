#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Connect {
    long long dist;
    int jb1, jb2;
};

long long Distance(const vector<long long>& a, const vector<long long>& b) {
    long long dx = a[0] - b[0];
    long long dy = a[1] - b[1];
    long long dz = a[2] - b[2];
    return dx*dx + dy*dy + dz*dz;
}

vector<long long> getxyz(const string &line) {
    vector<long long> v;
    size_t st = 0, c;
    while (st < line.size()) {
        c = line.find(',', st);
        if (c == string::npos) c = line.size();
        v.push_back(stoll(line.substr(st, c - st)));
        st = c + 1;
    }
    return v;
}

int findRoot(vector<int> &p, int x){
    return p[x] == x ? x : p[x] = findRoot(p, p[x]);
}

void unite(vector<int> &p, vector<int> &sz, int a, int b){
    a = findRoot(p, a);
    b = findRoot(p, b);
    if (a == b) return;
    if (sz[a] < sz[b]) swap(a, b);
    p[b] = a;
    sz[a] += sz[b];
}

int main() {
    ifstream in("p8.txt");
    vector<vector<long long>> Jbox;
    string line;

    while (getline(in, line))
        if (!line.empty()) Jbox.push_back(getxyz(line));

    int n = Jbox.size();
    vector<Connect> Pairs;

    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            Pairs.push_back({ Distance(Jbox[i], Jbox[j]), i, j });

    sort(Pairs.begin(), Pairs.end(),
        [](const Connect &A, const Connect &B){ return A.dist < B.dist; });

    vector<int> prnt(n), sz(n,1);
    for (int i = 0; i < n; i++) prnt[i] = i;

    int comp = n;
    int C1 = -1;
    int C2 = -1;

    for (size_t i = 0; i < Pairs.size(); ++i) {
        int a = Pairs[i].jb1;
        int b = Pairs[i].jb2;

        int rc1 = findRoot(prnt, a);
        int rc2 = findRoot(prnt, b);

        if (rc1 != rc2) {
            unite(prnt, sz, rc1, rc2);
            comp--;
            if (comp == 1) {
                C1 = a;
                C2 = b;
                break;
            }
        }

    }

    if (C1 == -1 || C2 == -1) {
        cout << 0 << endl;
        return 0;
    }

    long long prod = Jbox[C1][0] * Jbox[C2][0];

    cout << prod << endl;
    return 0;
}