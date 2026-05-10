#pragma once

#include <functional>

template<typename T>
struct BSTNode {
    T data;
    BSTNode *left, *right;
    BSTNode(T val): data{val}, left{nullptr}, right{nullptr} {}
};

template<typename T, typename Compare = std::less<T>>
class BST {
    public:
        BST();
        BST(const BST&) = delete;
        BST& operator=(const BST&) = delete;
        BST(BST&& other) noexcept;
        BST& operator=(BST&& other) noexcept;
        ~BST();

        void insert(const T& val);
        void erase(const T& val);
        BSTNode<T>* find(const T& val) const;

    private:
        Compare cmp;
        BSTNode<T> *root;

        void clear(BSTNode<T>* node);
        BSTNode<T>* insert_helper(BSTNode<T>* node, const T& val);
        BSTNode<T>* erase_helper(BSTNode<T>* node, const T& val);
        BSTNode<T>* find_helper(BSTNode<T>* node, const T& val) const;
};

#include "bst.tpp"
