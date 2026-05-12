#include "binarytree/binary_tree.hpp"
#include <algorithm>
#include <iostream>

using namespace std;

bool check_symmetric(BTNode<int>* t1, BTNode<int>* t2) {
    if (t1 == nullptr) return t2 == nullptr;
    if (t2 == nullptr) return t1 == nullptr;

    if (t1->data != t2->data) return false;
    return check_symmetric(t1->left, t2->right) && check_symmetric(t1->right, t2->left);
}

bool is_symmetric(BTNode<int>* root) {
    if (root == nullptr) return true;
    return check_symmetric(root->left, root->right);
}


int main() {
    // symmetric:      1
    //                / \
    //               2   2
    //              / \ / \
    //             3  4 4  3
    BTNode<int> sym[7];
    sym[0] = {3, nullptr, nullptr};
    sym[1] = {4, nullptr, nullptr};
    sym[2] = {2, &sym[0], &sym[1]};
    sym[3] = {1, &sym[2], &sym[4]};
    sym[4] = {2, &sym[5], &sym[6]};
    sym[5] = {4, nullptr, nullptr};
    sym[6] = {3, nullptr, nullptr};
    cout << "symmetric: " << is_symmetric(&sym[3]) << endl;     // expected: 1

    // not symmetric:  1
    //                / \
    //               2   2
    //              /   /
    //             3   3
    BTNode<int> asym[5];
    asym[0] = {3, nullptr, nullptr};
    asym[1] = {2, &asym[0], nullptr};
    asym[2] = {1, &asym[1], &asym[3]};
    asym[3] = {2, &asym[4], nullptr};
    asym[4] = {3, nullptr, nullptr};
    cout << "not symmetric: " << is_symmetric(&asym[2]) << endl; // expected: 0
}
