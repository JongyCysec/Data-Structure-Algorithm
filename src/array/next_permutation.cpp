#include <vector>
#include <algorithm>
#include <iostream>
#include "../../include/random.hpp"

using namespace std;

void nextPermutation(vector<int>* v_ptr){
    vector<int>& v = *v_ptr;
    if (v.empty() || v.size() == 1) return;

    int suffixStart = v.size() -1;
    for (int i=v.size()-2; i>=0; i--) {
        if (v[i] > v[i+1]) suffixStart = i;
        else break;
    }

    if (suffixStart == 0) reverse(v.begin(), v.end());

    auto it = upper_bound(v.rbegin(), v.rend()-(suffixStart+1), v[suffixStart-1]);

    swap(v[suffixStart-1], *it);

    reverse(v.begin() + suffixStart, v.end());
}

int main() {

    int numTests = 1000;

    while (numTests--) {
        vector<int> v1 = genRandomIntVec(1, 1000, 30);
        vector<int> v2(v1);
        vector<int> original(v1);

        next_permutation(v1.begin(), v1.end());
        // next_permutation(v2.begin(), v2.end());
        nextPermutation(&v2);

        if (v1 != v2) {
            cout << "Error: v1 & v2 not equal" << endl;;

            cout << "input : ";
            for (int x : original) cout << x << " ";
            cout << endl;
            

            cout << "v1 : ";
            for (int x : v1) cout << x << " ";
            cout << endl;

            cout << "v2 : ";
            for (int x : v2) cout << x << " ";
            cout << endl;

            return 0;
        }
    }

    cout << "Success" << endl;
}
