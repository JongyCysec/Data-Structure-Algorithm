#include "binarytree/binary_tree.hpp"
#include <vector>
#include <stack>
#include <iostream>

using namespace std;

void left_boundary(const BTNode<int>* node, vector<int>& ret) {
    if (node == nullptr) return;
    if (node->left == nullptr && node->right == nullptr) return;

    ret.push_back(node->data);

    if (node->left != nullptr) left_boundary(node->left, ret);
    else left_boundary(node->right, ret);
}

void leaves(const BTNode<int>* node, vector<int>& ret) {
    if (node == nullptr) return;
    if (node->left == nullptr && node->right == nullptr) {
        ret.push_back(node->data);
        return;
    }

    leaves(node->left, ret);
    leaves(node->right, ret);
}

void right_boundary(const BTNode<int>* node, vector<int>& ret) {
    stack<int> st;
    auto curr = node;

    while (curr) {
        if (curr->left == nullptr && curr->right == nullptr) break;

        st.push(curr->data);
        if (curr->right == nullptr) curr = curr->left;
        else curr = curr->right;
    }

    while (!st.empty()) {
        ret.push_back(st.top());
        st.pop();
    }
} 

vector<int> boundary(const BTNode<int>* root) {
    vector<int> ret;
    ret.push_back(root->data);

    left_boundary(root->left, ret);
    leaves(root->left, ret);
    leaves(root->right, ret);
    right_boundary(root->right, ret);

    return ret;
}


// Helper: build a BTNode
BTNode<int>* node(int val, BTNode<int>* l = nullptr, BTNode<int>* r = nullptr) {
    return new BTNode<int>{val, l, r};
}

// Print boundary result
void print(const vector<int>& v) {
    for (int i = 0; i < (int)v.size(); i++) {
        if (i) cout << " -> ";
        cout << v[i];
    }
    cout << '\n';
}

int main() {
    /*
     * Test 1:
     *         1
     *        / \
     *       2   3
     *      / \   \
     *     4   5   6
     *        / \
     *       7   8
     *
     * Expected boundary: 1 -> 2 -> 4 -> 7 -> 8 -> 6 -> 3
     */
    auto* t1 = node(1,
        node(2, node(4), node(5, node(7), node(8))),
        node(3, nullptr, node(6))
    );
    cout << "Test 1: "; print(boundary(t1));

    /*
     * Test 2 (right-skewed):
     *     1
     *      \
     *       2
     *        \
     *         3
     *
     * Expected boundary: 1 -> 3 -> 2  (left boundary empty, leaf=3, right boundary reversed)
     */
    auto* t2 = node(1, nullptr, node(2, nullptr, node(3)));
    cout << "Test 2: "; print(boundary(t2));

    /*
     * Test 3 (single node):
     * Expected boundary: 1
     */
    auto* t3 = node(1);
    cout << "Test 3: "; print(boundary(t3));

    /*
     * Test 4 (complete binary tree):
     *       1
     *      / \
     *     2   3
     *    / \ / \
     *   4  5 6  7
     *
     * Expected boundary: 1 -> 2 -> 4 -> 5 -> 6 -> 7 -> 3
     */
    auto* t4 = node(1,
        node(2, node(4), node(5)),
        node(3, node(6), node(7))
    );
    cout << "Test 4: "; print(boundary(t4));
}
