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

    vector<int> parent(n), sz(n,1);
    for (int i = 0; i < n; i++) parent[i] = i;

    int limit = min((int)Pairs.size(), 1000);
    for (int i = 0; i < limit; i++)
        unite(parent, sz, Pairs[i].jb1, Pairs[i].jb2);

    vector<long long> comp(n, 0);
    for (int i = 0; i < n; i++)
        comp[ findRoot(parent, i) ]++;

    vector<long long> sizes;
    for (long long s : comp) if (s > 0) sizes.push_back(s);
    sort(sizes.begin(), sizes.end(), greater<long long>());

    long long ans = 1;
    for (int i = 0; i < 3; i++) ans *= sizes[i];

    cout << ans << endl;
}