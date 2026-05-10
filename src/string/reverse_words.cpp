#include <string>
#include <iostream>
#include <cctype>

using namespace std;

string reverseWords(const string& s) {
    string ret = "";

    int wordStart = s.size()-1, wordEnd = s.size()-1;
    while (true) {
        while (wordStart > 0 && !isspace(s[wordStart-1])) wordStart--;
        ret += s.substr(wordStart, wordEnd - wordStart + 1);
        if (wordStart != 0) ret += " ";

        if (wordStart == 0) break;
        wordStart--;
        while (wordStart > 0 && isspace(s[wordStart])) wordStart--; 
        wordEnd = wordStart;
    }
    
    return ret;

}

int main() {
    string s = "Alice like Bob very much";
    cout << reverseWords(s);
}
