#include <vector>
#include <iostream>

using namespace std;

int dx[] = {1, 0, -1, 0};
int dy[] = {0, 1, 0, -1};

vector<int> ReadSpiral(vector<vector<int>>* v_ptr) {
    vector<vector<int>>& v = *v_ptr;
    int n = v.size();
    vector<int> ret;

    int dir = 0;
    int x = 0, y = 0;

    for (int i=0; i<16; i++) {
        ret.push_back(v[y][x]);
        v[y][x] = 0;
        
        int nx = x + dx[dir], ny = y+dy[dir];
        if (nx < 0 || nx >=n || ny < 0 || ny >= n || v[ny][nx] == 0) {
            dir = (dir+1)%4;
            nx = x + dx[dir]; ny = y + dy[dir];
        }

        x = nx; y = ny;
    }

    return ret;

}

int main() {
    vector<vector<int>> v(4,vector<int>(4));
    for (int i=0; i <4; i++) {
        for (int j=0; j<4; j++) {
            v[i][j] = 4*i + j + 1;
        }
    }

    auto res = ReadSpiral(&v);
    for (int x : res) cout << x << " ";
}
