#include "binarytree/binary_tree.hpp"
#include <vector>
#include <unordered_map>
#include <iostream>

using namespace std;

BTNode<int>* restoreHelper(
     const vector<int>& preorder, 
     int preorder_start, 
     int preorder_end, 
     int inorder_start, 
     int inorder_end, 
     unordered_map<int,int>& cache
) {
    if (preorder_start == preorder_end || inorder_start == inorder_end) return nullptr;

    BTNode<int>* ret = new BTNode<int>(preorder[preorder_start]);

    int inorder_root_idx = cache[preorder[preorder_start]];
    int n = inorder_root_idx - inorder_start;

    auto left = restoreHelper(preorder, preorder_start+1, preorder_start+n+1, inorder_start, inorder_root_idx, cache);
    auto right = restoreHelper(preorder, preorder_start+n+1, preorder_end, inorder_root_idx+1, inorder_end, cache);

    ret->left = left;
    ret->right = right;

    return ret;
}

BTNode<int>* restore(vector<int>& preorder, vector<int>& inorder) {
    unordered_map<int,int> cache;
    
    for (int i=0; i<inorder.size(); i++) cache[inorder[i]]= i;

    return restoreHelper(preorder, 0, preorder.size(), 0, inorder.size(), cache);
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
    vector<int> preorder = {4, 2, 1, 3, 6, 5, 7};
    vector<int> inorder  = {1, 2, 3, 4, 5, 6, 7};

    BTNode<int>* root = restore(preorder, inorder);

    cout << "preorder  : ";
    for (int v : preorder) cout << v << " ";
    cout << "\n";

    cout << "inorder   : ";
    printInorder(root);
    cout << "\n";
}
