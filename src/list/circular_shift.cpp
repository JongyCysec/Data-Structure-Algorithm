#include "../../include/list.hpp"
#include <vector>

using namespace std;

Node* shiftRight(Node* l, int k) {
    int len = 0;
    Node* p = l->next;

    while(p) {
        len++; 
        if (p->next == nullptr) {
            p->next = l->next;
            break;
        }
        p=p->next;
    }

    p = l->next;
    k = k % len;
    for (int i=1; i<len-k; i++) {
        p = p->next; 
    }
    l->next = p->next;
    p->next = nullptr;

    return l;
}

int main() {
    vector<int> data = {1,2,3,4,5,6,7};
    Node* l = buildList(data);

    l = shiftRight(l, 3);
    printList(l);
}
