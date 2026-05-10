#pragma once

template <typename T>
struct BTNode {
    T data;
    BTNode<T>* left, *right;
    BTNode<T>(): data{}, left{nullptr}, right{nullptr} {} 
    BTNode<T>(T _data): data{_data}, left{nullptr}, right{nullptr} {}
    BTNode<T>(T _data, BTNode* _left, BTNode* _right): data{_data}, left{_left}, right{_right} {}
};

template<typename T>
struct BTNodeWithParent{
    T data;
    BTNodeWithParent<T>* left, *right, *parent;
};
