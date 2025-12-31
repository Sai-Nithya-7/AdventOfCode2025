#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

vector<vector<char>> rolls;

bool check8(int r, int c) {
    if (rolls[r][c] != '@') return false;
    
    int neib = 0;
    int cols = rolls[r].size();
    int rows = rolls.size();

    if (r>0 && c>0 && rolls[r-1][c-1] == '@') neib++;
    if (r>0 && rolls[r-1][c] == '@') neib++;
    if (r>0 && c<cols-1 && rolls[r-1][c+1] == '@') neib++;

    if (c>0 && rolls[r][c-1] == '@') neib++;
    if (c<cols-1 && rolls[r][c+1] == '@') neib++;

    if (r<rows-1 && c>0 && rolls[r+1][c-1] == '@') neib++;
    if (r<rows-1 && rolls[r+1][c] == '@') neib++;
    if (r<rows-1 && c<cols-1 && rolls[r+1][c+1] == '@') neib++;

    return neib < 4;
}

int main() {
    string row;
    ifstream fin("p4.txt");

    while (getline(fin, row)) {
        vector<char> line(row.begin(), row.end());
        rolls.push_back(line);
    }
    int numR = 0;
    int cols = rolls[0].size();
    int rows = rolls.size();

    while(true) {

        vector<int> rROW, rCOL;

        for (int i=0; i<rolls.size(); i++) {
            for (int j=0; j<rolls[i].size(); j++) {
                if (rolls[i][j] == '@') {
                    if(check8(i,j)) {
                        rROW.push_back(i);
                        rCOL.push_back(j);
                    }
                }
            }
        }

        if (rROW.empty()) break;

        for (size_t k = 0; k < rROW.size(); ++k) {
            int r = rROW[k];
            int c = rCOL[k];
            rolls[r][c] = 'x';
        }
        numR += (int)rROW.size();

    }
    cout << numR << endl;
    return 0;    
}