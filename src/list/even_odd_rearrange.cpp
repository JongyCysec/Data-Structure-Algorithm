#include "../../include/list.hpp"
#include <vector>

using namespace std;

void rearrange(Node* l) {
    Node* even_list_dummy_head = new Node(0);
    Node* odd_list_dummy_head = new Node(0);

    Node* even_ptr = even_list_dummy_head;
    Node* odd_ptr = odd_list_dummy_head;

    int turn = 0;
    Node* p = l->next;

    while(p != nullptr) {
        if (turn==0) {
            even_ptr->next = p;
            even_ptr = even_ptr->next;
        }
        else {
            odd_ptr->next = p;
            odd_ptr = odd_ptr->next;
        }

        turn ^= 1;
        p = p->next;
    }
    
    odd_ptr->next = nullptr;
    even_ptr->next = odd_list_dummy_head->next;
    l->next = even_list_dummy_head->next;

    delete even_list_dummy_head;
    delete odd_list_dummy_head;
}

int main() {
    vector<int> data = {0,1,2,3,4,5,6,7};
    Node* l = buildList(data);

    rearrange(l);
    printList(l);
}
