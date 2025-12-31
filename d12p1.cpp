#include <fstream>
#include <vector>
#include <cstring>
#include <iostream>

using namespace std;

struct Point {
    int x, y;
};

struct Shape {
    vector<Point> cells;
    int wd, ht;
};

const char* SHAPE_DATA[6][3] = {
    {"#..", "##.", "###"},
    {"###", ".#.", "###"},
    {"..#", "###", "###"},
    {"#.#", "###", "##."},
    {"#..", "##.", ".##"},
    {"###", "#.#", "#.#"}
};

Shape parseShape(const char* lines[3]) {
    Shape shape;
    shape.ht = 3;
    shape.wd = 3;
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (lines[i][j] == '#') {
                Point p = {j, i};
                shape.cells.push_back(p);
            }
        }
    }
    return shape;
}

vector<Shape> allFlips(const Shape& original) {
    vector<Shape> flips;
    
    for (int flip = 0; flip < 2; flip++) {
        for (int rot = 0; rot < 4; rot++) {
            Shape s;
            for (const Point& p : original.cells) {
                Point np = p;

                for (int r = 0; r < rot; r++) {
                    int temp = np.x;
                    np.x = -np.y;
                    np.y = temp;
                }

                if (flip == 1) {
                    np.x = -np.x;
                }
                
                s.cells.push_back(np);
            }

            int minx = 1000000, miny = 1000000;
            int maxx = -1000000, maxy = -1000000;
            for (const Point& p : s.cells) {
                if (p.x < minx) minx = p.x;
                if (p.y < miny) miny = p.y;
                if (p.x > maxx) maxx = p.x;
                if (p.y > maxy) maxy = p.y;
            }
            
            for (Point& p : s.cells) {
                p.x -= minx;
                p.y -= miny;
            }
            
            s.wd = maxx - minx + 1;
            s.ht = maxy - miny + 1;

            bool unq = true;
            for (const Shape& val : flips) {
                if (val.wd == s.wd && val.ht == s.ht) {
                    bool same = true;
                    for (int i = 0; i < s.cells.size(); i++) {
                        if (s.cells[i].x != val.cells[i].x || s.cells[i].y != val.cells[i].y) {
                            same = false;
                            break;
                        }
                    }
                    if (same) {
                        unq = false;
                        break;
                    }
                }
            }
            
            if (unq) {
                flips.push_back(s);
            }
        }
    }
    
    return flips;
}

bool canPlace(bool** grid, int wd, int ht, const Shape& shape, int x, int y) {
    if (x + shape.wd > wd || y + shape.ht > ht) {
        return false;
    }
    
    for (const Point& p : shape.cells) {
        if (grid[y + p.y][x + p.x]) {
            return false;
        }
    }
    return true;
}

void toggleShape(bool** grid, const Shape& shape, int x, int y, bool place) {
    for (const Point& p : shape.cells) {
        grid[y + p.y][x + p.x] = place;
    }
}

bool solve(bool** grid, int wd, int ht, const vector<vector<Shape>>& allOrientations, 
           vector<int>& counts, int shapeIdx, int remaining) {
    if (remaining == 0) {
        return true;
    }
    if (shapeIdx >= counts.size()) return false;

    if (counts[shapeIdx] == 0) {
        return solve(grid, wd, ht, allOrientations, counts, shapeIdx + 1, remaining);
    }

    for (const Shape& shape : allOrientations[shapeIdx]) {
        for (int y = 0; y <= ht - shape.ht; y++) {
            for (int x = 0; x <= wd - shape.wd; x++) {
                if (canPlace(grid, wd, ht, shape, x, y)) {
                    toggleShape(grid, shape, x, y, true);
                    counts[shapeIdx]--;
                    
                    if (solve(grid, wd, ht, allOrientations, counts, shapeIdx, remaining - 1)) {
                        return true;
                    }
                    
                    counts[shapeIdx]++;
                    toggleShape(grid, shape, x, y, false);
                }
            }
        }
    }

    return solve(grid, wd, ht, allOrientations, counts, shapeIdx + 1, remaining);
}

int main() {
    vector<Shape> shapes;
    for (int i = 0; i < 6; i++) {
        shapes.push_back(parseShape(SHAPE_DATA[i]));
    }

    vector<vector<Shape>> allOrientations;
    vector<int> shapeAreas;
    for (int i = 0; i < shapes.size(); i++) {
        allOrientations.push_back(allFlips(shapes[i]));
        shapeAreas.push_back(shapes[i].cells.size());
    }
    
    ifstream file("p12.txt");
    if (!file.is_open()) {
        cout << "Could not open p12.txt\n";
        return 1;
    }

    int possibleCount = 0;
    int regionCount = 0;
    
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        int wd = 0, ht = 0, pos = 0;
        while (pos < line.length() && line[pos] >= '0' && line[pos] <= '9') {
            wd = wd * 10 + (line[pos] - '0');
            pos++;
        }
        pos++;
        while (pos < line.length() && line[pos] >= '0' && line[pos] <= '9') {
            ht = ht * 10 + (line[pos] - '0');
            pos++;
        }
        pos += 2;

        vector<int> counts;
        for (int i = 0; i < 6; i++) {
            int count = 0;
            while (pos < line.length() && line[pos] >= '0' && line[pos] <= '9') {
                count = count * 10 + (line[pos] - '0');
                pos++;
            }
            counts.push_back(count);
            if (pos < line.length()) pos++;
        }
        
        regionCount++;

        int totalArea = 0;
        int totalPieces = 0;
        for (int i = 0; i < 6; i++) {
            totalArea += counts[i] * shapeAreas[i];
            totalPieces += counts[i];
        }
        
        if (totalArea > wd * ht) {
            continue;
        }
        
        bool** grid = new bool*[ht];
        for (int i = 0; i < ht; i++) {
            grid[i] = new bool[wd];
            memset(grid[i], 0, wd * sizeof(bool));
        }
        
        bool result = solve(grid, wd, ht, allOrientations, counts, 0, totalPieces);
        
        if (result) {
            possibleCount++;
        }
        
        for (int i = 0; i < ht; i++) {
            delete[] grid[i];
        }
        delete[] grid;
    }
    
    file.close();
    
    cout << "Total regions processed: " << regionCount << "\n";
    cout << "Possible fits: " << possibleCount << "\n";
    
    return 0;
}