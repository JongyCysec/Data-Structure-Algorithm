#pragma once

#include <iostream>
#include "rbtree.hpp"

template<typename T, typename Compare>
RBTree<T, Compare>::RBTree(): root{nullptr} {
    nil = new RBTreeNode<T>();
    nil->left = nil;
    nil->right = nil;
    root = nil;
}

template<typename T, typename Compare>
RBTree<T, Compare>::~RBTree() {
    clear(root);
    delete nil;
}

template<typename T, typename Compare>
RBTree<T, Compare>::RBTree(RBTree&& other) noexcept {
    nil = other.nil;
    root = other.root;
    other.nil = nullptr;
    other.root = nullptr;
}

template<typename T, typename Compare>
RBTree<T, Compare>& RBTree<T, Compare>::operator=(RBTree&& other) {
    if (this != &other) {
        clear(root);
        delete nil;

        nil = other.nil;
        root = other.root;
        other.nil = nullptr;
        other.root = nullptr;
    }
    return *this;
}

template<typename T, typename Compare>
void RBTree<T, Compare>::print() const {
    print_helper(root, "", false);
}

template<typename T, typename Compare>
RBTreeNode<T>* RBTree<T, Compare>::find(const T& val) const {
    auto ret = find_helper(root, val);
    if (ret == nil) return nullptr;
    else return ret;
}

template<typename T, typename Compare>
void RBTree<T, Compare>::insert(const T& val) {
    auto new_node = insert_helper(nil, root, val);
    if (new_node != nil) insert_fixup(new_node);
}

template<typename T, typename Compare>
void RBTree<T, Compare>::erase(const T& val) {
    auto res = erase_helper(nil, root, val);
    if (res.need_fixup) erase_fixup(res.replace);
}

template<typename T, typename Compare>
void RBTree<T, Compare>::print_helper(RBTreeNode<T>* node, const std::string& prefix, bool is_left) const {
    if (node == nil) return;

    std::cout << prefix;
    std::cout << (is_left ? "├── " : "└── ");
    std::cout << node->data << (node->color == NodeColor::RED ? "(R)" : "(B)") << "\n";

    print_helper(node->left,  prefix + (is_left ? "│   " : "    "), true);
    print_helper(node->right, prefix + (is_left ? "│   " : "    "), false);
}

template<typename T, typename Compare>
RBTreeNode<T>* RBTree<T, Compare>::get_sibling(RBTreeNode<T>* node) const {
    if (node->parent == nil) return nil;
    if (node == node->parent->left) return node->parent->right;
    else return node->parent->left;
}

template<typename T, typename Compare>
void RBTree<T, Compare>::left_rotate(RBTreeNode<T>* n) {
    auto nr = n->right;
    if (nr == nil) return;

    auto nrl = nr->left;
    n->right = nrl;
    if (nrl != nil) nrl->parent = n;

    nr->parent = n->parent;
    if (n->parent == nil) root = nr;
    else if (n->parent->left == n) n->parent->left = nr;
    else n->parent->right = nr;

    nr->left = n;
    n->parent = nr;
}

template<typename T, typename Compare>
void RBTree<T, Compare>::right_rotate(RBTreeNode<T>* n) {
    auto nl = n->left;
    if (nl == nil) return;

    auto nlr = nl->right;
    n->left = nlr;
    if (nlr != nil) nlr->parent = n;

    nl->parent = n->parent;
    if (n->parent == nil) root = nl;
    else if (n->parent->left == n) n->parent->left = nl;
    else n->parent->right = nl;

    nl->right = n;
    n->parent = nl;
}

template<typename T, typename Compare>
void RBTree<T, Compare>::clear(RBTreeNode<T>* node) {
    if (node == nullptr || node == nil) return;
    clear(node->left);
    clear(node->right);
    delete node;
}

template<typename T, typename Compare>
RBTreeNode<T>* RBTree<T, Compare>::find_helper(RBTreeNode<T>* node, const T& val) const {
    if (node == nil) return nil;

    if (cmp(val, node->data)) return find_helper(node->left, val);
    else if (cmp(node->data, val)) return find_helper(node->right, val);
    else return node;
}

template<typename T, typename Compare>
RBTreeNode<T>* RBTree<T, Compare>::insert_helper(RBTreeNode<T>* parent, RBTreeNode<T>* node, const T& val) {
    if (node == nil) {
        RBTreeNode<T>* new_node = new RBTreeNode<T>(val);

        new_node->left = nil;
        new_node->right = nil;
        new_node->parent = parent;
        new_node->color = NodeColor::RED;

        if (parent == nil) root = new_node;
        else {
            if (cmp(val, parent->data)) parent->left = new_node;
            else if (cmp(parent->data, val)) parent->right = new_node;
        }

        return new_node;
    }

    if (cmp(val, node->data)) return insert_helper(node, node->left, val);
    else if (cmp(node->data, val)) return insert_helper(node, node->right, val);
    else return nil;
}

/*
 * Double-Red Resolution (Caused by Insertion)
 *  Case 1. uncle == RED ("Recoloring")
 *  Case 2. uncle == BLACK (Base Case)
 *    2-1. Grand - Parent - Node (Linear)
 *    2-2. Grand - Parent - Node (zig-zag)
 */
template<typename T, typename Compare>
void RBTree<T, Compare>::insert_fixup(RBTreeNode<T>* node) {
    if (node->color != NodeColor::RED) return;
    if (node == root) {
        node->color = NodeColor::BLACK;
        return;
    }
    if (node->parent->color != NodeColor::RED) return;

    auto parent = node->parent;
    auto uncle = get_sibling(parent);
    auto grandparent = parent->parent;

    // Case 1.
    if (uncle->color == NodeColor::RED) {
        uncle->color = NodeColor::BLACK;
        parent->color = NodeColor::BLACK;
        grandparent->color = NodeColor::RED;

        insert_fixup(grandparent);
    }
    else {
        grandparent->color = NodeColor::RED;

        if (parent == grandparent->left) {
            // Case 2-1.
            if (node == parent->left) {
                right_rotate(grandparent);
                parent->color = NodeColor::BLACK;
            }
            // Case 2-2.
            else {
                left_rotate(parent);
                right_rotate(grandparent);
                node->color = NodeColor::BLACK;
            }
        }
        else {
            // Case 2-2.
            if (node == parent->left) {
                right_rotate(parent);
                left_rotate(grandparent);
                node->color = NodeColor::BLACK;
            }
            // Case 2-1.
            else {
                left_rotate(grandparent);
                parent->color = NodeColor::BLACK;
            }
        }
    }
}

/*
 * Double-Black Resolution (Caused by Erase)
 *  Case 1. sibling == RED
 *  Case 2. sibling == BLACK
 *    2-1. All children of sibling == BLACK
 *    2-2. One of child of sibling == RED
 *      2-2-1. Red nephew is far (linear)
 *      2-2-2. Red nephew is near (zig-zag)
 */
template<typename T, typename Compare>
typename RBTree<T, Compare>::EraseResult
RBTree<T, Compare>::erase_helper(RBTreeNode<T>* parent, RBTreeNode<T>* node, const T& val) {
    if (node == nil) return EraseResult{nil, false};

    if (cmp(val, node->data)) return erase_helper(node, node->left, val);
    else if (cmp(node->data, val)) return erase_helper(node, node->right, val);
    else {
        if (node->left == nil) {
            auto nr = node->right;
            if (node == parent->left) parent->left = nr;
            else parent->right = nr;

            nr->parent = parent;

            bool need_fixup = node->color == NodeColor::BLACK;
            if (parent == nil) root = nr;

            delete node;
            return EraseResult{nr, need_fixup};
        }
        else if (node->right == nil) {
            auto nl = node->left;
            if (node == parent->left) parent->left = nl;
            else parent->right = nl;

            nl->parent = parent;

            bool need_fixup = node->color == NodeColor::BLACK;
            if (parent == nil) root = nl;

            delete node;
            return EraseResult{nl, need_fixup};
        }
        else {
            auto successor = node->right;
            while (successor->left != nil) successor = successor->left;

            node->data = successor->data;
            return erase_helper(node, node->right, successor->data);
        }
    }
}

template<typename T, typename Compare>
void RBTree<T, Compare>::erase_fixup(RBTreeNode<T>* node) {
    auto sibling = get_sibling(node);
    auto parent = node->parent;

    // Base
    if (node == root || node->color == NodeColor::RED) {
        node->color = NodeColor::BLACK;
        return;
    }

    // Case 1
    if (sibling->color == NodeColor::RED) {
        sibling->color = NodeColor::BLACK;
        parent->color = NodeColor::RED;

        if (sibling == parent->right) left_rotate(parent);
        else right_rotate(parent);

        erase_fixup(node);
    }
    else {
        // Case 2-1.
        if (sibling->left->color == NodeColor::BLACK && sibling->right->color == NodeColor::BLACK) {
            if (sibling != nil) sibling->color = NodeColor::RED;

            if (parent->color == NodeColor::RED) parent->color = NodeColor::BLACK;
            else erase_fixup(parent);
        }
        else {
            if (sibling == parent->left) {
                // Case 2-2-1.
                if (sibling->left->color == NodeColor::RED) {
                    sibling->color = parent->color;
                    parent->color = NodeColor::BLACK;
                    sibling->left->color = NodeColor::BLACK;

                    right_rotate(parent);
                    return;
                }
                // Case 2-2-2.
                else {
                    sibling->color = NodeColor::RED;
                    sibling->right->color = NodeColor::BLACK;

                    left_rotate(sibling);
                    erase_fixup(node);
                }
            }
            else {
                // Case 2-2-2.
                if (sibling->left->color == NodeColor::RED) {
                    sibling->color = NodeColor::RED;
                    sibling->left->color = NodeColor::BLACK;

                    right_rotate(sibling);
                    erase_fixup(node);
                }
                // Case 2-2-1.
                else {
                    sibling->color = parent->color;
                    parent->color = NodeColor::BLACK;
                    sibling->right->color = NodeColor::BLACK;

                    left_rotate(parent);
                    return;
                }
            }
        }
    }
}

template<typename T, typename Compare>
int RBTree<T, Compare>::check_rb_properties(RBTreeNode<T>* node) const {
    if (node == nil) return 0;

    if (node->color == NodeColor::RED) {
        assert(node->left->color  == NodeColor::BLACK && "RED node has RED left child");
        assert(node->right->color == NodeColor::BLACK && "RED node has RED right child");
    }

    int left_bh  = check_rb_properties(node->left);
    int right_bh = check_rb_properties(node->right);
    assert(left_bh == right_bh && "black-height mismatch");

    return left_bh + (node->color == NodeColor::BLACK ? 1 : 0);
}

template<typename T, typename Compare>
void RBTree<T, Compare>::check_bst_order(RBTreeNode<T>* node, std::vector<T>& result) const {
    if (node == nil) return;
    check_bst_order(node->left, result);
    result.push_back(node->data);
    check_bst_order(node->right, result);
}

template<typename T, typename Compare>
void RBTree<T, Compare>::validate() const {
    assert(root->color == NodeColor::BLACK && "root is not BLACK");
    check_rb_properties(root);

    std::vector<T> result;
    check_bst_order(root, result);
    for (int i = 1; i < (int)result.size(); i++)
        assert(cmp(result[i-1], result[i]) && "BST order violated");
}
