#include <queue>
#include <iostream>

using namespace std;

// Support max() with O(1) time complexity
class MyQueue {
    public:
        void push(int x) {
            Q.push(x); 
            while (!DQ.empty() && DQ.back() < x) {
                DQ.pop_back();
            }
            DQ.push_back(x);
        }     

        void pop() {
            int ret = Q.front();
            if (ret == DQ.front()) {
                DQ.pop_front();
            } 
            Q.pop();
        }

        int max() {
            return DQ.front();
        }

    private:
        queue<int> Q;
        deque<int> DQ;
};

int main() {
    MyQueue Q;
    Q.push(3);
    cout << "Max = " << Q.max() << endl;
    Q.push(4);
    cout << "Max = " << Q.max() << endl;
    Q.push(1);
    cout << "Max = " << Q.max() << endl;
    Q.push(5);
    cout << "Max = " << Q.max() << endl;
}
