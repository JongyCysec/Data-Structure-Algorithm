#include "../../include/list.hpp"
#include <vector>

using namespace std;

void deleteDuplicates(Node* l) {
    Node* head = l->next;
    Node* curr = head->next;
    Node* prev = head;

    if (curr == nullptr) return;

    while (curr != nullptr) {
        if (prev->val == curr->val) {
            prev->next = curr->next;
            Node* tmp = curr;
            curr = curr->next;
            delete(tmp); 
        }
        else {
            prev = prev->next;
            curr = curr->next;
        }
    }

}

int main() {
    vector<int> data = {2,2,3,5,5,7,9,9,11};
    Node* l = buildList(data);

    deleteDuplicates(l);
    printList(l);
}
