#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

int maxR(vector<int> vect) {
    if (vect.empty()) return -1;
    auto maxi = max_element(vect.begin(), vect.end());
    return *maxi;
}

int main() {
    string bank;
    ifstream fin("p3.txt");

    int sumJ = 0;

    while (getline(fin, bank)) {
        vector<char> battr(bank.begin(), bank.end());
        
        int maxJ = 0;

        for (int m=9; m>0; m--) {
            auto it = std::find(battr.begin(), battr.end(), char('0' + m));

            if (it != battr.end()) {
                vector<int> rem;
                for (auto iter = it + 1; iter != battr.end(); iter++) {
                    rem.push_back(*iter - '0');
                }
                
                int n = maxR(rem);
                
                if (n != -1) {
                    int J = m * 10 + n;
                    
                    maxJ = max(maxJ, J);
                }
            }
        }
        sumJ += maxJ;
    }
    cout << sumJ << endl;
    return 0;    
}
