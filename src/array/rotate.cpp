#include <vector>
#include <iostream>

using namespace std;

const int N = 10;

void rotate(vector<vector<int>>& v) {
    int n = v.size(); 
    for (int i=0; i<n/2; i++) {
        for (int j=i; j<n-i-1; j++) {
            int val = v[i][j];
            int val_90 = v[j][n-i-1];
            int val_180 = v[n-i-1][n-j-1];
            int val_270 = v[n-j-1][i];

            v[i][j] = val_270;
            v[j][n-i-1] = val;
            v[n-i-1][n-j-1] = val_90;
            v[n-j-1][i] = val_180;

            // cout << val << " " << val_90 << " " << val_180 << " " << val_270 << endl;
        }
    }
}

void print(vector<vector<int>>& v) {
    for (int i=0; i<v.size(); i++) {
        for (int j=0; j<v[i].size(); j++) {
            cout << v[i][j] << " ";            
        }
        cout << endl;
    }
}

int main() {
    vector<vector<int>> v(N,vector<int>(N));

    for (int i=0; i<N; i++) {
        for (int j=0; j<N; j++) {
            v[i][j] = i*N + j;
        } 
    }
    
    rotate(v);
    print(v);
}
