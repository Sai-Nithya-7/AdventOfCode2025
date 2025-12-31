#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <algorithm>

using namespace std;

struct Point {
    long long x, y;
    bool operator<(const Point& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
};

bool isIn(long long px, long long py, const vector<Point>& plg) {
    int n = plg.size();
    int ovl = 0;
    
    for (int i = 0; i < n; i++) {
        long long x1 = plg[i].x;
        long long y1 = plg[i].y;
        long long x2 = plg[(i + 1) % n].x;
        long long y2 = plg[(i + 1) % n].y;
        
        if ((y1 <= py && y2 > py) || (y2 <= py && y1 > py)) {
            double intersectX = x1 + (double)(py - y1) * (x2 - x1) / (y2 - y1);
            if (px < intersectX) {
                ovl++;
            }
        }
    }
    
    return ovl % 2 == 1;
}

bool isRec(long long minX, long long maxX, long long minY, long long maxY, const vector<Point>& plg) {
    if (!isIn(minX, minY, plg)) return false;
    if (!isIn(maxX, minY, plg)) return false;
    if (!isIn(minX, maxY, plg)) return false;
    if (!isIn(maxX, maxY, plg)) return false;

    int n = plg.size();
    for (int i = 0; i < n; i++) {
        long long x1 = plg[i].x;
        long long y1 = plg[i].y;
        long long x2 = plg[(i + 1) % n].x;
        long long y2 = plg[(i + 1) % n].y;
        
        if (x1 > minX && x1 < maxX && y1 > minY && y1 < maxY) return false;
        if (x2 > minX && x2 < maxX && y2 > minY && y2 < maxY) return false;

        if (x1 == x2) {
            if (x1 > minX && x1 < maxX) {
                long long yMin = min(y1, y2);
                long long yMax = max(y1, y2);
                if (!(yMax < minY || yMin > maxY)) return false;
            }
        }
        if (y1 == y2) {
            if (y1 > minY && y1 < maxY) {
                long long xMin = min(x1, x2);
                long long xMax = max(x1, x2);
                if (!(xMax < minX || xMin > maxX)) return false;
            }
        }
    }
    
    return true;
}

int main() {
    ifstream fin("p9.txt");
    vector<Point> red;
    set<Point> redSet;
    long long x, y;
    char comma;
    
    while (fin >> x >> comma >> y) {
        Point p = {x, y};
        red.push_back(p);
        redSet.insert(p);
    }
    fin.close();
    
    int n = red.size();
    long long maxArea = 0;
    
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            Point p1 = red[i];
            Point p2 = red[j];
            
            if (p1.x == p2.x || p1.y == p2.y) continue;
            
            long long minX = min(p1.x, p2.x);
            long long maxX = max(p1.x, p2.x);
            long long minY = min(p1.y, p2.y);
            long long maxY = max(p1.y, p2.y);
            
            if (isRec(minX, maxX, minY, maxY, red)) {
                long long area = (maxX - minX + 1) * (maxY - minY + 1);
                maxArea = max(maxArea, area);
            }
        }
    }
    
    cout << maxArea << endl;
    
    return 0;
}