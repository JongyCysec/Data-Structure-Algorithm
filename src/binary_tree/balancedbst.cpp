#include "binarytree/binary_tree.hpp"
#include <algorithm>
#include <iostream>

using namespace std;

struct BalancedStatusWithHeight {
    bool balanced;
    int height;
};

BalancedStatusWithHeight checkBalanced(BTNode<int>* root) {
    if (root == nullptr) return BalancedStatusWithHeight{true, -1}; 
    
    auto left_status = checkBalanced(root->left);
    if (!left_status.balanced) return left_status;

    auto right_status = checkBalanced(root->right);
    if (!right_status.balanced) return right_status;

    bool isBalanced = abs(left_status.height - right_status.height) <= 1;
    int height = max(left_status.height, right_status.height) + 1;
    return BalancedStatusWithHeight{isBalanced, height};
}

bool isBalanced(BTNode<int>* root) {
    return checkBalanced(root).balanced;
}

int main() {
    // balanced:   2
    //            / \
    //           1   3
    BTNode<int> balanced[3];
    balanced[0] = {1, nullptr, nullptr};
    balanced[1] = {2, &balanced[0], &balanced[2]};
    balanced[2] = {3, nullptr, nullptr};
    cout << "balanced: " << isBalanced(&balanced[1]) << endl;   // expected: 1

    // unbalanced: 1
    //              \
    //               2
    //                \
    //                 3
    BTNode<int> unbalanced[3];
    unbalanced[0] = {1, nullptr, &unbalanced[1]};
    unbalanced[1] = {2, nullptr, &unbalanced[2]};
    unbalanced[2] = {3, nullptr, nullptr};
    cout << "unbalanced: " << isBalanced(&unbalanced[0]) << endl; // expected: 0
}
