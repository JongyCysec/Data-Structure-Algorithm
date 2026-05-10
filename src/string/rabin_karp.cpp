#include <string>
#include <iostream>
#include <cmath>

using namespace std;

int rabinKarp(const string &t, const string &s) {
    int windowSize = s.size();
    int base = 26;
    int q = 1000000007;

    long long hash_t=0 ,hash_s=0;
    int msb = 1;

    for (int i=0; i<windowSize; i++) {
        hash_s = (hash_s * base + s[i]) % q;
        hash_t = (hash_t * base + t[i]) % q;
        msb = (i == 0) ? 1 : ((msb * base) % q);
    }

    int ptr = 0;
    while (ptr + windowSize - 1 < t.size()) {
        if (hash_s == hash_t && t.compare(ptr, windowSize, s) == 0) return ptr; 
        if (ptr + windowSize == t.size()) return -1;

        hash_t = (hash_t - (t[ptr] * msb) % q + q);
        hash_t = (hash_t * base + t[ptr+windowSize] ) % q;
        ptr++;
    }

    return -1;
}

int main() {
    string s = "hello";
    string t = "hell helli break hello your helly";
    cout << "Idx : " << rabinKarp(t, s) << endl;
}
