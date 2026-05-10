#include <vector>
#include <iostream>

using namespace std;

struct Node {
    int val;
    Node* next;
    Node(){}
    Node(int _val):val{_val},next{nullptr}{}
};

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

Node* buildList(const vector<int>& v){
    if (v.empty()) return nullptr;

    // Sentinel
    Node* head = new Node(0);
    Node* tail = head;

    for (int i=0; i<v.size(); i++) {
        tail->next = new Node(v[i]);
        tail = tail->next;
    }

    return head;
}

void printList(Node* l) {
    // skip sentinel
    l = l->next;

    while (l != nullptr) {
        cout << l->val << " ";
        l = l->next;
    }
    cout << endl;
}

int main() {
    vector<int> data = {1,2,3,4,5,6,7};
    Node* l = buildList(data);

    l = deleteKthNode(l, 7);
    printList(l);
}
