#pragma once

#include "bst.hpp"

template<typename T, typename Compare>
BST<T, Compare>::BST() {
    root = nullptr;
}

template<typename T, typename Compare>
BST<T, Compare>::BST(BST&& other) noexcept {
    root = other.root;
    other.root = nullptr;
}

template<typename T, typename Compare>
BST<T, Compare>& BST<T, Compare>::operator=(BST&& other) noexcept {
    if (this != &other) {
        clear(root);
        root = other.root;
        other.root = nullptr;
    }
    return *this;
}

template<typename T, typename Compare>
BST<T, Compare>::~BST() {
    clear(root);
}

template<typename T, typename Compare>
void BST<T, Compare>::insert(const T& val) {
    root = insert_helper(root, val);
}

template<typename T, typename Compare>
void BST<T, Compare>::erase(const T& val) {
    root = erase_helper(root, val);
}

template<typename T, typename Compare>
BSTNode<T>* BST<T, Compare>::find(const T& val) const {
    return find_helper(root, val);
}

template<typename T, typename Compare>
void BST<T, Compare>::clear(BSTNode<T>* node) {
    if (node == nullptr) return;
    clear(node->left);
    clear(node->right);
    delete node;
}

template<typename T, typename Compare>
BSTNode<T>* BST<T, Compare>::insert_helper(BSTNode<T>* node, const T& val) {
    if (node == nullptr) {
        return new BSTNode<T>(val);
    }

    if (cmp(val, node->data)) node->left = insert_helper(node->left, val);
    else if (cmp(node->data, val)) node->right = insert_helper(node->right, val);

    return node;
}

template<typename T, typename Compare>
BSTNode<T>* BST<T, Compare>::erase_helper(BSTNode<T>* node, const T& val) {
    if (node == nullptr) return nullptr;

    if (cmp(val, node->data)) node->left = erase_helper(node->left, val);
    else if (cmp(node->data, val)) node->right = erase_helper(node->right, val);
    else {
        if (node->left == nullptr) {
            auto ret = node->right;
            delete node;
            return ret;
        }

        if (node->right == nullptr) {
            auto ret = node->left;
            delete node;
            return ret;
        }

        // Have 2 children
        auto successor = node->right;
        while (successor->left != nullptr) successor = successor->left;

        node->data = successor->data;
        node->right = erase_helper(node->right, successor->data);
    }

    return node;
}

template<typename T, typename Compare>
BSTNode<T>* BST<T, Compare>::find_helper(BSTNode<T>* node, const T& val) const {
    if (node == nullptr) return nullptr;

    if (cmp(val, node->data)) return find_helper(node->left, val);
    else if (cmp(node->data, val)) return find_helper(node->right, val);
    else return node;
}
