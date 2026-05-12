#include <iostream>
#include "utils/random.hpp"
#include "list/list.hpp"

using namespace std;


Node* merge(Node* l1, Node* l2) {
    Node dummy(0);
    Node* tail = &dummy;

    while (l1 != nullptr && l2 != nullptr) {
        if (l1->val <= l2->val) {
            tail->next = l1;
            l1 = l1->next;
        }
        else {
            tail->next = l2;
            l2 = l2->next;
        }
        tail = tail->next;
    }

    if (l1 != nullptr) tail->next = l1;
    else if (l2 != nullptr) tail->next = l2;

    return dummy.next;
}


int main() {
    vector<int> data1 = {10, 13, 15, 20, 120};
    vector<int> data2 = {14, 24, 80, 200};

    auto l1 = buildList(data1);
    auto l2 = buildList(data2);

    printList(l1);
    printList(l2);

    auto l3 = merge(l1, l2);
    printList(l3);
}
