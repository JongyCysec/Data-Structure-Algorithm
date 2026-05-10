#include <string>
#include <iostream>
#include <cctype>

using namespace std;

bool IsPalindrom(const string& s) {
    int start = 0, end = s.size()-1;

    while (start < end) {
        while (!isalpha(s[start])) start++;
        while (!isalpha(s[end])) end--;
        
        if (start >= end) return true;

        if (tolower(s[start]) != tolower(s[end])) return false;
        start++;end--;
    }
    
    return true;
}

int main() {
    string s = "A man, a plan, a canal, Panama";
    cout << IsPalindrom(s);
}
