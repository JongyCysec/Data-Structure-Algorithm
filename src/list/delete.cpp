#include <vector>
#include <iostream>
#include "list/list.hpp"

using namespace std;

void deleteNode(Node* e) {
    Node* nextNode = e->next;
    int nextVal = nextNode->val;

    e->val = nextVal;
    e->next = nextNode->next;

    delete nextNode;
}


int main() {
    vector<int> data = {1,2,3,4,5,6,7};
    Node* l = buildList(data);

    deleteNode(l->next->next);
    printList(l);
}
