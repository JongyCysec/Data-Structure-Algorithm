#include "../../include/list.hpp"
#include <vector>

using namespace std;

Node* arrangeByPivot(Node* l, int pivot) {
    Node* less_dummy_head = new Node(0);
    Node* equal_dummy_head = new Node(0);
    Node* greater_dummy_head = new Node(0);

    // skip sentinel
    Node* p = l->next;
    Node* less_iter = less_dummy_head;
    Node* equal_iter = equal_dummy_head;
    Node* greater_iter = greater_dummy_head;

    while (p != nullptr) {
        int val = p->val;

        if (val < pivot) {
            less_iter->next = p;
            less_iter = less_iter->next;
        }
        else if (val == pivot) {
            equal_iter->next = p;
            equal_iter = equal_iter->next;
        }
        else {
            greater_iter->next = p;
            greater_iter = greater_iter->next;
        }

        p = p->next;
    }

    greater_iter->next = nullptr;
    equal_iter->next = greater_dummy_head->next;
    less_iter->next = equal_dummy_head->next;

    delete equal_dummy_head;
    delete greater_dummy_head;

    return less_dummy_head;
}

int main() {
    vector<int> data = {3,1,5,9,11,3,4,8,10,2};
    Node* l = buildList(data);
    printList(arrangeByPivot(l, 7));
}
