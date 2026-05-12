#include "heap/heap.hpp"
#include <iostream>

int main() {
    // max-heap (default: less<int>)
    Heap<int> h;
    for (int val : {3, 1, 4, 1, 5, 9, 2, 6}) {
        h.insert(val);
    }

    std::cout << "top: " << h.top() << "\n";  // expected: 9

    std::cout << "pop order: ";
    for (int i = 0; i < 8; i++) {
        std::cout << h.pop() << " ";
    }
    std::cout << "\n";  // expected: 9 6 5 4 3 2 1 1

    // min-heap (greater<int>)
    Heap<int, std::greater<int>> min_h;
    for (int val : {3, 1, 4, 1, 5, 9, 2, 6}) {
        min_h.insert(val);
    }

    std::cout << "min top: " << min_h.top() << "\n";  // expected: 1

    std::cout << "min pop order: ";
    for (int i = 0; i < 8; i++) {
        std::cout << min_h.pop() << " ";
    }
    std::cout << "\n";  // expected: 1 1 2 3 4 5 6 9

    // heapsort ascending (default)
    std::vector<int> v1 = {3, 1, 4, 1, 5, 9, 2, 6};
    heapsort(v1);
    std::cout << "heapsort asc: ";
    for (int x : v1) std::cout << x << " ";
    std::cout << "\n";  // expected: 1 1 2 3 4 5 6 9

    // heapsort descending
    std::vector<int> v2 = {3, 1, 4, 1, 5, 9, 2, 6};
    heapsort(v2, [](const int& a, const int& b){ return a > b; });
    std::cout << "heapsort desc: ";
    for (int x : v2) std::cout << x << " ";
    std::cout << "\n";  // expected: 9 6 5 4 3 2 1 1

    return 0;
}
