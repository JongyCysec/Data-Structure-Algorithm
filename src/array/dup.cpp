#include <vector>
#include <iostream>

using namespace std;

// It is guaranteed that given array is sorted
// Return the number of valid elements
int EraseDuplicates(vector<int>* v_ptr) {
    vector<int>& v = *v_ptr;

    int write = 1;

    for (int i = 1; i<v.size(); i++) {
        if (v[write-1] != v[i]) {
            v[write++] = v[i]; 
        }
    } 
    
    return write;
}

int main() {
    vector<int> v{2,3,5,5,7,11,11,11,13};
    int res = EraseDuplicates(&v);

    for (int x : v) {
        cout << x << " ";
    }
    cout << endl;

    cout << "Res is "  << res << endl;
}
