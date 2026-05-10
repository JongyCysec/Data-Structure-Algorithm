#include <iostream>
#include "../../include/random.hpp"

using namespace std;

struct Node {
    int val;
    Node* next;

    Node(){}
    Node(int _val):val{_val}, next{nullptr} {}
};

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

void printList(Node* l) {
    while (l != nullptr) {
        cout << l->val << " ";
        l = l->next;
    }
    cout << endl;
}

Node* buildList(const vector<int>& v) {
    Node* head = new Node(v[0]);
    Node* tail = head;

    for (int i=1; i<v.size(); i++) {
        tail->next = new Node(v[i]);
        tail = tail->next;
    }

    return head;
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
