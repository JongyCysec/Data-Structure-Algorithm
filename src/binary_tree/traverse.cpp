#include "binarytree/binary_tree.hpp"
#include <iostream>

using namespace std;

void preorder(BTNode<int>* root) {
    if (root != nullptr) {
        cout << root->data << " ";
        preorder(root->left);
        preorder(root->right);
    } 
}

void postorder(BTNode<int>* root) {
    if (root != nullptr) {
        postorder(root->left);
        postorder(root->right);
        cout << root->data << " ";
    } 

}

void inorder(BTNode<int>* root) {
    if (root != nullptr) {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    } 

}

int main() {
    BTNode<int> nodes[7];
    for (int i = 0; i < 7; i++) {
        nodes[i].data = i + 1;
    }
    //        4
    //       / \
    //      2   6
    //     / \ / \
    //    1  3 5  7
    nodes[3].left  = &nodes[1];
    nodes[3].right = &nodes[5];
    nodes[1].left  = &nodes[0];
    nodes[1].right = &nodes[2];
    nodes[5].left  = &nodes[4];
    nodes[5].right = &nodes[6];

    cout << "preorder : ";
    preorder(&nodes[3]);
    cout << endl;

    cout << "inorder : ";
    inorder(&nodes[3]);
    cout << endl;

    cout << "postorder : ";
    postorder(&nodes[3]);
    cout << endl;
}
