#include <iostream>
#include "hash_table/hash_table.hpp"

void test_chaining() {
    std::cout << "=== HashTable (Chaining) ===\n";
    HashTable<int> ht;

    // insert
    ht.insert(1);
    ht.insert(2);
    ht.insert(3);
    ht.insert(2);  // duplicate

    std::cout << "size after inserting {1,2,3,2}: " << ht.size() << "\n";  // expect 3

    // find
    std::cout << "find(2): " << ht.find(2) << "\n";  // expect 1
    std::cout << "find(9): " << ht.find(9) << "\n";  // expect 0

    // erase
    ht.erase(2);
    std::cout << "size after erase(2): " << ht.size() << "\n";  // expect 2
    std::cout << "find(2) after erase: " << ht.find(2) << "\n";  // expect 0
}

void test_open_addressing() {
    std::cout << "=== HashTable (Open Addressing) ===\n";
    HashTable<int, HashTableOpenAddressing<int>> ht;

    // insert
    ht.insert(1);
    ht.insert(2);
    ht.insert(3);
    ht.insert(2);  // duplicate

    std::cout << "size after inserting {1,2,3,2}: " << ht.size() << "\n";  // expect 3

    // find
    std::cout << "find(2): " << ht.find(2) << "\n";  // expect 1
    std::cout << "find(9): " << ht.find(9) << "\n";  // expect 0

    // erase
    ht.erase(2);
    std::cout << "size after erase(2): " << ht.size() << "\n";  // expect 2
    std::cout << "find(2) after erase: " << ht.find(2) << "\n";  // expect 0
}

int main() {
    test_chaining();
    test_open_addressing();
    return 0;
}
