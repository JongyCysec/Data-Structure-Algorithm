#include <stack>
#include <iostream>

using namespace std;

// Support max() within O(1) time complexity
class MyStack {
    public:
        bool empty() {
            return s.empty();
        }

        int top() {
            return s.top().x;
        }

        int pop() {
            int ret = s.top().x;
            s.pop();
            return ret; 
        }

        void push(int val) {
            int m = val;
            if (!empty()) m = std::max(m, s.top().max); 
            s.push(Element{val, m});
        }
        
        int max() {
            return s.top().max;
        }

    private:
        struct Element {
            int x, max;
        };
        stack<Element> s; 
};

int main() {
    MyStack s;
    s.push(3);
    s.push(2);
    s.push(1);
    s.push(4);
    s.pop();

    cout << "Max = " << s.max() << endl;
}
