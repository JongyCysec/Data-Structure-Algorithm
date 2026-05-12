#include "binarytree/binary_tree.hpp"
#include <iostream>

using namespace std;

struct Status {
    // Then number of nodes belonging to subtree
    int n;

    // If "n" == 2, current subtree is ancestor
    BTNode<int>* ancestor;
};

Status lca_helper(BTNode<int>* root, BTNode<int>* n1, BTNode<int>* n2) {
    if (root == nullptr) return {0, nullptr};

    auto left_status = lca_helper(root->left, n1, n2);
    auto right_status = lca_helper(root->right, n1, n2);

    if (left_status.n == 2) return left_status;
    if (right_status.n == 2) return right_status;

    int n = left_status.n + right_status.n + (root == n1 ? 1 : 0) + (root == n2 ? 1 : 0);
    return Status{n, n == 2 ? root : nullptr};
}

BTNode<int>* lca(BTNode<int>* root, BTNode<int>* n1, BTNode<int>* n2) {
    return lca_helper(root, n1, n2).ancestor;
}

int main() {
    //        4
    //       / \
    //      2   6
    //     / \ / \
    //    1  3 5  7
    BTNode<int> nodes[7];
    nodes[0] = {1, nullptr, nullptr};
    nodes[1] = {2, &nodes[0], &nodes[2]};
    nodes[2] = {3, nullptr, nullptr};
    nodes[3] = {4, &nodes[1], &nodes[5]};
    nodes[4] = {5, nullptr, nullptr};
    nodes[5] = {6, &nodes[4], &nodes[6]};
    nodes[6] = {7, nullptr, nullptr};

    BTNode<int>* root = &nodes[3];
    cout << "lca(1, 3) = " << lca(root, &nodes[0], &nodes[2])->data << endl; // expected: 2
    cout << "lca(1, 7) = " << lca(root, &nodes[0], &nodes[6])->data << endl; // expected: 4
    cout << "lca(5, 7) = " << lca(root, &nodes[4], &nodes[6])->data << endl; // expected: 6
    cout << "lca(2, 6) = " << lca(root, &nodes[1], &nodes[5])->data << endl; // expected: 4
}
