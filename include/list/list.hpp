#pragma once

#include <vector>

struct Node {
    int val;
    Node* next;
    Node() {}
    Node(int _val): val{_val}, next{nullptr}{}
};

Node* buildList(const std::vector<int>& v);
void printList(Node* l);
