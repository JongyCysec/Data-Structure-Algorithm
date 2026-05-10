#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;


struct Module {
    int x, y, z;
    Module(): x{0}, y{0}, z{0} {}
    Module(int _x, int _y, int _z): x{_x}, y{_y}, z{_z}{}

    bool operator<(const Module& m) const {
        if (x != m.x) return x < m.x;
        else if (y != m.y) return y < m.y;
        else return z < m.z;
    }

    bool operator>(const Module& m) const {
        if (x != m.x) return x > m.x;
        else if (y != m.y) return y > m.y;
        else return z > m.z;
    }
};

bool compare(const Module& m1, const Module& m2) {
    if (m1.x != m2.x) return m1.x < m2.x;
    else if (m1.y != m2.y) return m1.y < m2.y;
    else return m1.z < m2.z;
}


int main() {
    vector<Module> v;

    v.push_back(Module(10,10,10));
    v.push_back(Module(2,1,3));
    v.push_back(Module(2,3,3));
    v.push_back(Module(1,2,3));

    cout << "Sorting asending..." << endl;
    sort(v.begin(), v.end());
    for (int i=0; i<v.size(); i++) {
        Module& m = v[i];
        cout << m.x << " " << m.y << " " << m.z << endl;
    }

    cout << "Sorting desending..." << endl;
    sort(v.begin(), v.end(), greater<Module>());
    for (int i=0; i<v.size(); i++) {
        Module& m = v[i];
        cout << m.x << " " << m.y << " " << m.z << endl;
    }

}

