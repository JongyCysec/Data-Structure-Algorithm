#include "binarytree/binary_tree.hpp"
#include <vector>
#include <iostream>

using namespace std;

BTNode<int>* reconstruct_helper(const vector<int*>& preorder, int start, int end) {
    if (start >= end) return nullptr;
    if (preorder[start] == nullptr) return nullptr;

    BTNode<int>* node = new BTNode<int>(*preorder[start]);

    int left_subtree_end = -1;
    int cnt = 0;

    if (preorder[start+1] == nullptr) left_subtree_end = start+2;
    else {
        cnt = 2;
    }

    for (int i=start+2; i<end; i++) {
        int* val_ptr = preorder[i];

        if (val_ptr) cnt += 1;
        else cnt -= 1;

        if (cnt == 0) {
            left_subtree_end = i+1;
            break;
        }
    }

    node->left = reconstruct_helper(preorder, start+1, left_subtree_end);
    node->right = reconstruct_helper(preorder, left_subtree_end, end);

    return node;
}

BTNode<int>* reconstruct(const vector<int*>& preorder) {
    return reconstruct_helper(preorder, 0, preorder.size());
}

void printInorder(BTNode<int>* root) {
    if (!root) return;
    printInorder(root->left);
    cout << root->data << " ";
    printInorder(root->right);
}

int main() {
    //       4
    //      / \
    //     2   6
    //    / \ / \
    //   1  3 5  7
    // preorder with null marks: 4 2 1 N N 3 N N 6 5 N N 7 N N
    int v1=1, v2=2, v3=3, v4=4, v5=5, v6=6, v7=7;
    vector<int*> preorder = {
        &v4,
          &v2,
            &v1, nullptr, nullptr,
            &v3, nullptr, nullptr,
          &v6,
            &v5, nullptr, nullptr,
            &v7, nullptr, nullptr,
    };

    BTNode<int>* root = reconstruct(preorder);

    cout << "inorder: ";
    printInorder(root);
    cout << "\n"; // expected: 1 2 3 4 5 6 7
}
