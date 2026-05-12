#include "bst/bst.hpp"
#include <iostream>
#include <cassert>

void test_insert() {
    BST<int> tree;

    tree.insert(5);
    tree.insert(3);
    tree.insert(7);
    tree.insert(1);
    tree.insert(4);

    assert(tree.find(5) != nullptr);
    assert(tree.find(3) != nullptr);
    assert(tree.find(7) != nullptr);
    assert(tree.find(1) != nullptr);
    assert(tree.find(4) != nullptr);
    assert(tree.find(9) == nullptr);

    // 중복 삽입 — 동일 노드여야 함
    auto* node = tree.find(5);
    tree.insert(5);
    assert(tree.find(5) == node);

    std::cout << "test_insert passed\n";
}

void test_erase() {
    // 자식 없는 노드 삭제
    {
        BST<int> tree;
        tree.insert(5);
        tree.insert(3);
        tree.erase(3);
        assert(tree.find(3) == nullptr);
        assert(tree.find(5) != nullptr);
    }

    // 자식 하나인 노드 삭제
    {
        BST<int> tree;
        tree.insert(5);
        tree.insert(3);
        tree.insert(2);
        tree.erase(3);  // 왼쪽 자식(2)만 있음
        assert(tree.find(3) == nullptr);
        assert(tree.find(2) != nullptr);
        assert(tree.find(5) != nullptr);
    }

    // 자식 둘인 노드 삭제
    {
        BST<int> tree;
        tree.insert(5);
        tree.insert(3);
        tree.insert(7);
        tree.insert(1);
        tree.insert(4);
        tree.erase(3);  // 자식 1, 4
        assert(tree.find(3) == nullptr);
        assert(tree.find(1) != nullptr);
        assert(tree.find(4) != nullptr);
        assert(tree.find(5) != nullptr);
    }

    // root 삭제
    {
        BST<int> tree;
        tree.insert(5);
        tree.insert(3);
        tree.insert(7);
        tree.erase(5);
        assert(tree.find(5) == nullptr);
        assert(tree.find(3) != nullptr);
        assert(tree.find(7) != nullptr);
    }

    // 없는 값 삭제 — crash 없어야 함
    {
        BST<int> tree;
        tree.insert(5);
        tree.erase(99);
        assert(tree.find(5) != nullptr);
    }

    std::cout << "test_erase passed\n";
}

void test_find() {
    BST<int> tree;

    assert(tree.find(1) == nullptr);  // 빈 트리

    tree.insert(10);
    tree.insert(5);
    tree.insert(15);

    auto* node = tree.find(10);
    assert(node != nullptr);
    assert(node->data == 10);

    assert(tree.find(5)  != nullptr);
    assert(tree.find(15) != nullptr);
    assert(tree.find(99) == nullptr);

    std::cout << "test_find passed\n";
}

int main() {
    test_insert();
    test_erase();
    test_find();

    std::cout << "all tests passed\n";
    return 0;
}
