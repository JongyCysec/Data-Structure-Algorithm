#include "list.hpp"
#include <iostream>

Node* buildList(const std::vector<int>& v) {
    if (v.empty()) return nullptr;

    // Sentinel
    Node* head = new Node(0);
    Node* tail = head;

    for (int i = 0; i < (int)v.size(); i++) {
        tail->next = new Node(v[i]);
        tail = tail->next;
    }

    return head;
}

void printList(Node* l) {
    // skip sentinel
    l = l->next;

    while (l != nullptr) {
        std::cout << l->val << " ";
        l = l->next;
    }
    std::cout << std::endl;
}
