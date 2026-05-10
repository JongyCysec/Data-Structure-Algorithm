#include <vector>
#include <iostream>
#include <algorithm>

using namespace std;

void ApplyPermutation(vector<int>* A_ptr, vector<int>* P_ptr) {
    vector<int>& A = *A_ptr;
    vector<int>& P = *P_ptr;

    for (int i=0; i<A.size(); i++) {
        while (i != P[i]) {
            swap(A[i], A[P[i]]);
            swap(P[i], P[P[i]]);
        }
    }
}

int main() {
    vector<int> A{1,2,3,4};
    vector<int> P{2,0,1,3};
    ApplyPermutation(&A, &P);

    for (int x : A) cout << x << " ";

}
