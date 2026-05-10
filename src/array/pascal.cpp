#include <vector>
#include <iostream>

using namespace std;

void PrintPascal(int n) {
    vector<int> oddLine(n, 0);
    vector<int> evenLine(n, 0);

    oddLine[0] = 1;
    cout << oddLine[0] << endl;

    for (int i=2; i<=n; i++) {
        if (i%2==0) {
            for (int j=0; j<i; j++) {
                evenLine[j] = oddLine[j];
                if (j > 0) evenLine[j] += oddLine[j-1];
                cout << evenLine[j] << " ";
            }
            cout << endl;
        }
        else {
            for (int j=0; j<i; j++) {
                oddLine[j] = evenLine[j];
                if (j > 0) oddLine[j] += evenLine[j-1];
                cout << oddLine[j] << " ";
            }
            cout << endl;
        }
    }
}

int main() {
    PrintPascal(10); 
}
