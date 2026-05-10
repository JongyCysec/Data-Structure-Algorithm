#include <vector>
#include <iostream>

using namespace std;

int maxDiff(const vector<int>& v) {
    if (v.empty()) return 0;

    int currMin = v[0], currMaxDiff = 0;
    for (int i=1; i<v.size(); i++) {
        int currDiff = v[i] - currMin;
        currMaxDiff = max(currMaxDiff, currDiff);
        currMin = min(currMin, v[i]);
    }

    return currMaxDiff;
}


int maxDiff2(const vector<int>& v) {
    if (v.empty()) return 0;

    vector<int> cache(v.size());
    
    int currMin = v[0], currMaxDiff = 0;
    cache[0] = 0;

    for (int i=1; i<v.size(); i++) {
        currMaxDiff = max(currMaxDiff, v[i] - currMin);
        currMin = min(currMin, v[i]);
        cache[i] = currMaxDiff;
    }

    int currMax = v.back(), totalMaxDiff = 0;
    for (int i=v.size()-1; i>=0; i--) {
        totalMaxDiff = max(totalMaxDiff, cache[i-1] + currMax - v[i]);
        currMax = max(currMax, v[i]);
    }

    return totalMaxDiff;
}

int main() {

    // random_device rd;
    // mt19937 gen(rd());
    // uniform_int_distribution<int> dis (1, 1000);
    //
    // int numTests = 10;
    // vector<int> v(100);
    // while (numTests--) {
    // }

    vector<int> v = {310,315, 275, 295, 260, 270, 290, 230, 255, 250};
    int res = maxDiff(v);

    cout << "Ans is " << res << endl;
}
