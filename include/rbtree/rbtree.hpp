#pragma once

#include <cassert>
#include <functional>
#include <vector>
#include <string>

enum class NodeColor {RED, BLACK};

template<typename T>
struct RBTreeNode {
    T data;
    NodeColor color;
    RBTreeNode<T> *left, *right, *parent;

    RBTreeNode(): left{nullptr}, right{nullptr}, parent{nullptr}, color{NodeColor::BLACK} {}
    RBTreeNode(const T& val): data{val}, left{nullptr}, right{nullptr}, parent{nullptr}, color{NodeColor::BLACK} {}
};

template<typename T, typename Compare=std::less<T>>
class RBTree {
    public:
        RBTree();
        ~RBTree();
        RBTree(const RBTree&) = delete;
        RBTree& operator=(const RBTree&) = delete;
        RBTree(RBTree&& other) noexcept;
        RBTree& operator=(RBTree&& other);

        /* For Validation & Debug */
        RBTreeNode<T>* get_root() const { return root; }
        RBTreeNode<T>* get_nil()  const { return nil; }
        int  check_rb_properties(RBTreeNode<T>* node) const;
        void check_bst_order(RBTreeNode<T>* node, std::vector<T>& result) const;
        void validate() const;

        void print() const;

        RBTreeNode<T>* find(const T& val) const;
        void insert(const T& val);
        void erase(const T& val);

    private:
        Compare cmp;
        RBTreeNode<T> *root, *nil;

        void print_helper(RBTreeNode<T>* node, const std::string& prefix, bool is_left) const;
        RBTreeNode<T>* get_sibling(RBTreeNode<T>* node) const;
        void left_rotate(RBTreeNode<T>* n);
        void right_rotate(RBTreeNode<T>* n);
        void clear(RBTreeNode<T>* node);
        RBTreeNode<T>* find_helper(RBTreeNode<T>* node, const T& val) const;
        RBTreeNode<T>* insert_helper(RBTreeNode<T>* parent, RBTreeNode<T>* node, const T& val);
        void insert_fixup(RBTreeNode<T>* node);

        struct EraseResult {
            RBTreeNode<T>* replace;
            bool need_fixup;
        };
        EraseResult erase_helper(RBTreeNode<T>* parent, RBTreeNode<T>* node, const T& val);
        void erase_fixup(RBTreeNode<T>* node);
};

#include "rbtree.tpp"
