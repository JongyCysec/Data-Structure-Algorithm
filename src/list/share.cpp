#include <utility>

using namespace std;

struct Node {
    Node* next;
};

bool shareSuffix(Node* l1, Node* l2) {
    int len1 = 0, len2 = 0;

    Node *p1 = l1, *p2 = l2;

    while(p1 != nullptr) {
        len1++;
        p1 = p1->next;
    }

    while(p2 != nullptr) {
        len2++;
        p2 = p2->next;
    }

    if (len1 < len2) {
        swap(l1, l2);
        swap(len1, len2);
    }

    p1 = l1; p2 = l2;
    for (int i=0; i<len1-len2; i++) p1 = p1->next;

    while (p1 != nullptr && p2 != nullptr) {
        if (p1 == p2) return true;
        p1 = p1->next;
        p2 = p2->next;
    }

    return false;
} 

int main() {
    return 0;
}
