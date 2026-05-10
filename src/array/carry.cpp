#include <vector>
#include <iostream>

using namespace std;

void increment(vector<int>* v_ptr) {
    vector<int>& v = *v_ptr;
    bool carry = false;

    v[v.size()-1] = (v[v.size()-1] + 1) % 10;
    if (v.back() == 0) carry = true;

    int p = v.size() -2;
    while (carry == true) {
        if (p < 0) {
            v[0] = 1;
            v.push_back(0);
            return;
        }

        v[p] = (v[p] + 1) % 10;

        if (v[p] != 0) carry = false;
        else p--;
    }
}

int main() {
    vector<int> v{1,2,9};
    increment(&v);

    for (int i=0; i<v.size(); i++) {
        cout << v[i] << " ";
    }

}
