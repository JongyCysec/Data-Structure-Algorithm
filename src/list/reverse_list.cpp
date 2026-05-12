#include <iostream>
#include <vector>
#include "list/list.hpp"

using namespace std;


void reverseList(Node* head, int s, int f) {
    vector<Node*> sublist;
    int idx = 0;
    Node* tail = head->next;
    Node *left_boundary, *right_boundary;

    if (s==0) left_boundary = head;

    for (int i=0; i<=f; i++) {
        if (s <= i && i <= f) sublist.push_back(tail);
        if (i == s-1) left_boundary = tail;
        if (i == f) right_boundary = tail->next;
        tail = tail->next;
    }

    Node* ptr = left_boundary;
    for (int i=sublist.size()-1; i>=0; i--) {
        Node* e = sublist[i];
        ptr->next = e;
        ptr = ptr->next;
    }

    ptr->next = right_boundary;
    
}

int main() {
    vector<int> data = {1,2,3,4,5,6,7,8, 9,10};    
    Node* l = buildList(data);
    printList(l);
    reverseList(l, 4, 8);
    printList(l);
}
