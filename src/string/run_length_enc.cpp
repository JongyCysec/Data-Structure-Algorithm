#include <string>
#include <iostream>
#include <sstream>

using namespace std;

string encode(const string& s) {
    string ret = "";
    int start = 0;

    while (start < s.size()) {
        int len = 1;
        while (start < s.size() -1 && s[start+1] == s[start]) {
            start++;
            len++;
        }

        ret += to_string(len);
        ret.push_back(s[start]);
        start++;
    }

    return ret;
}

string decode(const string& s) {
    string ret = "";

    int len;
    char c;

    stringstream ss(s);
    while (ss >> len) {
        ss >> c;
        for (int i=0; i<len; i++) ret.push_back(c);
    }

    return ret;
}

int main() {
    string s = "aaaabbcccdd";
    cout << "Encoded Stirng : " << encode(s) << endl;
    cout << "Decoded Stirng : " << decode(encode(s)) << endl;
}
