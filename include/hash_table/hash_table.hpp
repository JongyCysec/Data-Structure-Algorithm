#pragma once

#include <vector>
#include <list>

template<typename T>
class HashTableChain;

template<typename T, typename HT = HashTableChain<T>>
class HashTable {
public: 
    HashTable();
    ~HashTable() = default;

    void insert(const T& val);
    void insert(T&& val);
    bool find(const T& val) const;
    void erase(const T& val);
    size_t size() const;

private:
    HT _hashtable;
};

template<typename T>
class HashTableChain {
public:
    explicit HashTableChain(size_t capacity=16);
    ~HashTableChain() = default;

    // Member Functions
    void insert(const T& val);
    void insert(T&& val);
    bool find(const T& val) const;
    void erase(const T& val);
    size_t size() const;

private:
    std::vector<std::list<T>> buckets;
    size_t num_elts;
    void rehash();
};

template<typename T>
class HashTableOpenAddressing {
public:
    explicit HashTableOpenAddressing();
    ~HashTableOpenAddressing() = default;

    // Member Functions
    void insert(const T& val);
    void insert(T&& val);
    bool find(const T& val) const;
    void erase(const T& val);
    size_t size() const;

private:
    enum class State {EMPTY, OCCUPIED, DELETED};
    struct Node{
        T key;
        State state;
    };
    std::vector<Node> table;
    size_t num_elts;
    void rehash();
};

#include "hash_table.tpp"
