#include <vector>
#include <iostream>

using namespace std;

struct Node {
    int val;
    Node* next;
    Node(){}
    Node(int _val):val{_val},next{nullptr}{}
};

void deleteNode(Node* e) {
    Node* nextNode = e->next;
    int nextVal = nextNode->val;

    e->val = nextVal;
    e->next = nextNode->next;

    delete nextNode;
}

Node* buildList(const vector<int>& v){
    if (v.empty()) return nullptr;

    Node* head = new Node(0);
    Node* tail = head;

    for (int i=0; i<v.size(); i++) {
        tail->next = new Node(v[i]);
        tail = tail->next;
    }

    return head;
}

void printList(Node* l) {
    while (l != nullptr) {
        cout << l->val << " ";
        l = l->next;
    }
    cout << endl;
}

int main() {
    vector<int> data = {1,2,3,4,5,6,7};
    Node* l = buildList(data);

    deleteNode(l->next->next);
    printList(l);
}
