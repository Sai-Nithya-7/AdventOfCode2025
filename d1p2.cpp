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
            int r = pos % 100;
            int zero1 = (r == 0) ? 100 : r;
            if (zero1 <= step) pwd += 1 + (step - zero1) / 100;

            step = step % 100;
            pos = ((pos - step) % 100 + 100) % 100;
        }
        else if (rot[0] == 'R') {
            int r = (100 - pos) % 100;
            int zero1 = (r == 0) ? 100 : r;
            if (zero1 <= step) pwd += 1 + (step - zero1) / 100;

            step = step % 100;
            pos = (pos + step) % 100;
        }
    }

    cout << pwd;
    return 0;
}