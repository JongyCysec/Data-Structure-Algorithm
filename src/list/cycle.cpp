#include <vector>
#include <iostream>

using namespace std;

struct Node {
    int val;
    Node* next;
};

Node* hasCycle(Node* l) {
    Node* p1 = l;
    Node* p2 = l;

    if (p1 == nullptr) return nullptr;
    if (p1->next == nullptr) return nullptr;

    while (p1 != nullptr) {
        p1 = p1->next->next;
        p2 = p2->next;

        // cycle exist
        if (p1 == p2) {
            int cycleLen = 1;
            Node* ptr = p1->next;

            while (ptr != p1) {
                cycleLen++;
                ptr = ptr->next;
            }


            Node* head = l, *ahead = l;
            for (int i=0; i<cycleLen; i++) {
                ahead = ahead -> next;
            }

            while (head != ahead) {
                head = head -> next;
                ahead = ahead -> next;
            }

            return head;
        }
    }

    
    return nullptr;
}

int main() {
    const int totalNodes = 10;
    const int cycleStartAt = 1; 
    
    vector<Node*> nodes;

    for (int i = 1; i <= totalNodes; ++i) {
        nodes.push_back(new Node{i, nullptr});
    }

    for (int i = 0; i < totalNodes - 1; ++i) {
        nodes[i]->next = nodes[i + 1];
    }

    nodes[totalNodes - 1]->next = nodes[cycleStartAt - 1];
    // nodes[totalNodes-1]->next = nullptr;

    Node* start = hasCycle(nodes[0]);

    if (start == nullptr) cout << "No Cycle" << endl;
    else cout << "Cycle starts at " << start->val;
}



