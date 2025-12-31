#include <iostream>
#include <fstream>
using namespace std;

int main() {
    string rot;
    int pwd = 0;
    int pos = 50;
    ifstream MyReadFile("p1.txt");

    while (getline(MyReadFile, rot)) {
        int step = stoi(rot.substr(1));
        if (rot[0] == 'L') {
            if ((pos = (pos - step) % 100) == 0) pwd += 1;
        }
        else if (rot[0] == 'R') {
            if ((pos = (pos + step) % 100) == 0) pwd += 1;
        }
    }

    cout << pwd;
    return 0;
}