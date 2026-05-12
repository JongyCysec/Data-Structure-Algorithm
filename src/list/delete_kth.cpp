#include <vector>
#include <iostream>
#include "list/list.hpp"

using namespace std;

Node* deleteKthNode(Node* l, int k) {
    // Considering sentinel node
    Node* p1 = l = l->next, *p2 = l = l->next;
    Node* prev=l;

    for (int i=0; i<k; i++) p1 = p1->next;

    while (p1 != nullptr) {
        p1 = p1->next;
        prev = p2;
        p2 = p2->next;
    }

    // delete
    prev->next = p2->next;
    delete p2;

    return l;
}

int main() {
    vector<int> data = {1,2,3,4,5,6,7};
    Node* l = buildList(data);

    l = deleteKthNode(l, 7);
    printList(l);
}
