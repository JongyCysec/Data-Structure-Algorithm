#include <iostream>
#include <string>

using namespace std;

// Conver 'a' -> 'dd'
// Erase 'b'
void replace(string& s) {
    int n = s.size();
    int write = 0;
    int a_cnt = 0;

    // Erase 'd'
    for (int i=0; i<n; i++) {
        if (s[i] != 'b') {
            s[write++] = s[i];
        } 
        if (s[i] == 'a') a_cnt++;
    }

    s.resize(write+a_cnt);

    int write_rev = write + a_cnt - 1;
    for (int i=write-1; i>=0; i--) {
        if (s[i] == 'a') {
            s[write_rev] = 'd';
            s[write_rev-1] = 'd';
            write_rev -= 2;
        }
        else {
            s[write_rev--] = s[i];
        }
    }
}

int main() {
    string s = "acdbbca";
    cout << s << endl;;
    replace(s);
    cout << s;
}
