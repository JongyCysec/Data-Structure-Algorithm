#include <vector>
#include <deque>
#include <iostream>
#include "binarytree/binary_tree.hpp"

using namespace std;


vector<int> inorder(BTNode<int>* root) {
    vector<int> ret;
    deque<pair<BTNode<int>*, bool>> st;

    st.push_back({root, false});

    while (!st.empty()) {
        auto node = st.back().first;
        bool isDone = st.back().second;
        st.pop_back();

        if (node == nullptr) continue;

        if (isDone) ret.push_back(node->data);
        else {
            if (node->right != nullptr) st.push_back({node->right, false});
            st.push_back({node, true});
            if (node->left != nullptr) st.push_back({node->left, false});
        }
    }

    return ret;
}

// O(1) Space Complexity
vector<int> inorderOpt(BTNodeWithParent<int>* root) {
    vector<int> ret;
    BTNodeWithParent<int>* prev = nullptr, *curr = root;

    while (curr) {
        BTNodeWithParent<int>* next = nullptr;

        if (prev == curr->parent) {
            if (curr->left) next = curr->left;
            else {
                ret.push_back(curr->data);
                next = (curr->right != nullptr) ? curr->right : curr->parent;
            }
        }
        else if (curr->left == prev){
            ret.push_back(curr->data);
            next = (curr->right != nullptr) ? curr->right : curr->parent;
        }
        else {
            next = curr->parent;
        }

        prev = curr;
        curr= next;
    }
    return ret;
}

int main() {
    //       4
    //      / \
    //     2   6
    //    / \ / \
    //   1  3 5  7
    BTNode<int> nodes[7];
    for (int i = 0; i < 7; i++) {
        nodes[i].data = i + 1;
    }
    nodes[3].left  = &nodes[1];
    nodes[3].right = &nodes[5];
    nodes[1].left  = &nodes[0];
    nodes[1].right = &nodes[2];
    nodes[5].left  = &nodes[4];
    nodes[5].right = &nodes[6];

    vector<int> result = inorder(&nodes[3]);
    for (int v : result) cout << v << " ";
    cout << "\n";

    //       4
    //      / \
    //     2   6
    //    / \ / \
    //   1  3 5  7
    BTNodeWithParent<int> pnodes[7];
    for (int i = 0; i < 7; i++) {
        pnodes[i].data = i + 1;
        pnodes[i].left = pnodes[i].right = pnodes[i].parent = nullptr;
    }
    auto link = [&](int p, int l, int r) {
        if (l != -1) { pnodes[p].left  = &pnodes[l]; pnodes[l].parent = &pnodes[p]; }
        if (r != -1) { pnodes[p].right = &pnodes[r]; pnodes[r].parent = &pnodes[p]; }
    };
    link(3, 1, 5);
    link(1, 0, 2);
    link(5, 4, 6);

    vector<int> resultOpt = inorderOpt(&pnodes[3]);
    for (int v : resultOpt) cout << v << " ";
    cout << "\n";
}


