#include "binarytree/binary_tree.hpp"
#include <iostream>

using namespace std;

BTNodeWithParent<int>* successor(BTNodeWithParent<int>* root) {
    auto iter = root;
    
    if (root->right != nullptr) {
        auto iter = root->right;
        
        while (iter->left) {
            iter = iter->left;
        }

        return iter;
    } 
    else {
        while (iter->parent != nullptr && iter->parent->right == iter) {
            iter = iter->parent;
        }
        return iter->parent;
    }
    
    return nullptr;
}

int main() {
    //       4
    //      / \
    //     2   6
    //    / \ / \
    //   1  3 5  7
    BTNodeWithParent<int> nodes[7];
    for (int i = 0; i < 7; i++) {
        nodes[i].data = i + 1;
        nodes[i].left = nodes[i].right = nodes[i].parent = nullptr;
    }
    auto link = [&](int parent, int left, int right) {
        if (left  != -1) { nodes[parent].left  = &nodes[left];  nodes[left].parent  = &nodes[parent]; }
        if (right != -1) { nodes[parent].right = &nodes[right]; nodes[right].parent = &nodes[parent]; }
    };
    link(3, 1, 5);
    link(1, 0, 2);
    link(5, 4, 6);

    // 각 노드의 successor 출력
    for (int i = 0; i < 7; i++) {
        auto s = successor(&nodes[i]);
        cout << nodes[i].data << " -> ";
        if (s) cout << s->data << "\n";
        else   cout << "null\n";  // 가장 큰 노드
    }
}
