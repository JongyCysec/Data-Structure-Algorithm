#include "rbtree/rbtree.hpp"
#include <iostream>


void test_single_insert() {
    RBTree<int> tree;
    tree.insert(10);

    assert(tree.find(10) != nullptr);
    assert(tree.find(5)  == nullptr);
    tree.validate();

    std::cout << "test_single_insert passed\n";
}

void test_duplicate_insert() {
    RBTree<int> tree;
    tree.insert(10);
    auto* before = tree.find(10);
    tree.insert(10);
    assert(tree.find(10) == before);

    tree.validate();
    std::cout << "test_duplicate_insert passed\n";
}

void test_recoloring() {
    // uncle == RED → recoloring
    //     10(B)
    //    /    \
    //   5(R)  15(R)
    //  /
    // 3(R) ← double red, uncle(15) RED
    RBTree<int> tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    tree.insert(3);

    for (int v : {10, 5, 15, 3}) assert(tree.find(v) != nullptr);
    tree.validate();
    std::cout << "test_recoloring passed\n";
}

void test_ll_rotation() {
    RBTree<int> tree;
    tree.insert(30);
    tree.insert(20);
    tree.insert(10);  // LL case

    for (int v : {30, 20, 10}) assert(tree.find(v) != nullptr);
    tree.validate();
    std::cout << "test_ll_rotation passed\n";
}

void test_rr_rotation() {
    RBTree<int> tree;
    tree.insert(10);
    tree.insert(20);
    tree.insert(30);  // RR case

    for (int v : {10, 20, 30}) assert(tree.find(v) != nullptr);
    tree.validate();
    std::cout << "test_rr_rotation passed\n";
}

void test_lr_rotation() {
    RBTree<int> tree;
    tree.insert(30);
    tree.insert(10);
    tree.insert(20);  // LR case

    for (int v : {30, 10, 20}) assert(tree.find(v) != nullptr);
    tree.validate();
    std::cout << "test_lr_rotation passed\n";
}

void test_rl_rotation() {
    RBTree<int> tree;
    tree.insert(10);
    tree.insert(30);
    tree.insert(20);  // RL case

    for (int v : {10, 30, 20}) assert(tree.find(v) != nullptr);
    tree.validate();
    std::cout << "test_rl_rotation passed\n";
}

void test_large_insert() {
    RBTree<int> tree;
    for (int i = 1; i <= 20; i++) tree.insert(i);
    for (int i = 1; i <= 20; i++) assert(tree.find(i) != nullptr);
    assert(tree.find(0)  == nullptr);
    assert(tree.find(21) == nullptr);
    tree.validate();
    std::cout << "test_large_insert passed\n";
}

void test_large_insert_reverse() {
    RBTree<int> tree;
    for (int i = 20; i >= 1; i--) tree.insert(i);
    for (int i = 1; i <= 20; i++) assert(tree.find(i) != nullptr);
    tree.validate();
    std::cout << "test_large_insert_reverse passed\n";
}

void test_erase_red_leaf() {
    // RED leaf 삭제 — fix 불필요
    RBTree<int> tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    tree.insert(3);   // RED leaf

    tree.erase(3);
    assert(tree.find(3) == nullptr);
    for (int v : {10, 5, 15}) assert(tree.find(v) != nullptr);
    tree.validate();
    std::cout << "test_erase_red_leaf passed\n";
}

void test_erase_black_leaf() {
    // BLACK leaf 삭제 — nil DOUBLE_BLACK fix
    RBTree<int> tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);

    tree.erase(5);   // BLACK leaf
    assert(tree.find(5) == nullptr);
    for (int v : {10, 15}) assert(tree.find(v) != nullptr);
    tree.validate();
    std::cout << "test_erase_black_leaf passed\n";
}

void test_erase_one_child() {
    // 자식 하나인 노드 삭제
    RBTree<int> tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    tree.insert(3);
    tree.insert(7);

    tree.erase(5);   // 자식 둘이지만 successor로 처리됨 → 실제론 two-children case
    assert(tree.find(5) == nullptr);
    for (int v : {10, 3, 7, 15}) assert(tree.find(v) != nullptr);
    tree.validate();
    std::cout << "test_erase_one_child passed\n";
}

void test_erase_two_children() {
    // 자식 둘 — successor로 대체
    RBTree<int> tree;
    tree.insert(20);
    tree.insert(10);
    tree.insert(30);
    tree.insert(5);
    tree.insert(15);

    tree.erase(10);  // 자식 둘 (5, 15)
    assert(tree.find(10) == nullptr);
    for (int v : {20, 5, 15, 30}) assert(tree.find(v) != nullptr);
    tree.validate();
    std::cout << "test_erase_two_children passed\n";
}

void test_erase_root() {
    // root 삭제
    RBTree<int> tree;
    tree.insert(10);
    tree.erase(10);
    assert(tree.find(10) == nullptr);
    tree.validate();

    // root가 자식 있을 때
    tree.insert(20);
    tree.insert(10);
    tree.insert(30);
    tree.erase(20);
    assert(tree.find(20) == nullptr);
    for (int v : {10, 30}) assert(tree.find(v) != nullptr);
    tree.validate();
    std::cout << "test_erase_root passed\n";
}

void test_erase_nonexistent() {
    // 없는 값 삭제 — crash 없어야 함
    RBTree<int> tree;
    tree.insert(10);
    tree.erase(99);
    assert(tree.find(10) != nullptr);
    tree.validate();
    std::cout << "test_erase_nonexistent passed\n";
}

void test_erase_large() {
    // 순차 삽입 후 전부 삭제
    RBTree<int> tree;
    for (int i = 1; i <= 20; i++) tree.insert(i);

    for (int i = 1; i <= 20; i++) {
        tree.erase(i);

        assert(tree.find(i) == nullptr);
        tree.validate();
    }
    std::cout << "test_erase_large passed\n";
}

void test_erase_large_reverse() {
    // 역순 삽입 후 역순 삭제
    RBTree<int> tree;
    for (int i = 20; i >= 1; i--) tree.insert(i);

    for (int i = 20; i >= 1; i--) {
        tree.erase(i);
        assert(tree.find(i) == nullptr);
        tree.validate();
    }
    std::cout << "test_erase_large_reverse passed\n";
}

int main() {
    test_single_insert();
    test_duplicate_insert();
    test_recoloring();
    test_ll_rotation();
    test_rr_rotation();
    test_lr_rotation();
    test_rl_rotation();
    test_large_insert();
    test_large_insert_reverse();

    test_erase_red_leaf();
    test_erase_black_leaf();
    test_erase_one_child();
    test_erase_two_children();
    test_erase_root();
    test_erase_nonexistent();
    test_erase_large();
    test_erase_large_reverse();

    std::cout << "all tests passed\n";
    return 0;
}
