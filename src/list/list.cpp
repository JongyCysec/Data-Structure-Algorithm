#include <list>
#include <iostream>
#include <iterator>
#include "../../include/random.hpp"

using namespace std;

void printList(list<int>& l) {
    for (auto it = l.begin(); it != l.end(); it++) {
        cout << *it << " ";
    }
    cout << endl;
}


int main() {
    list<int> l1 = {1,2,3};
    list<int> l2 = {4,5,6,7,8};

    auto begin = l2.begin();
    auto end = l2.begin();

    advance(begin, 1);
    advance(end, 3);

    l1.splice(++l1.begin(), l2, begin, end);

    printList(l1);
    printList(l2);
}
