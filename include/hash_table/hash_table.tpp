#pragma once

#include "hash_table.hpp"
#include <functional>
#include <algorithm>

/*
 * HashTable Implementation
 */
template<typename T, typename HT>
HashTable<T, HT>::HashTable(): _hashtable{} {}

template<typename T, typename HT>
void HashTable<T, HT>::insert(const T& val) {
    _hashtable.insert(val);
}

template<typename T, typename HT>
void HashTable<T, HT>::insert(T&& val) {
    _hashtable.insert(std::move(val));
}

template<typename T, typename HT>
bool HashTable<T, HT>::find(const T& val) const {
    return _hashtable.find(val);
}

template<typename T, typename HT>
void HashTable<T, HT>::erase(const T& val) {
    _hashtable.erase(val);
}

template<typename T, typename HT>
size_t HashTable<T, HT>::size() const {
    return _hashtable.size();
}

/*
 * HashTable Chaining Implementation
 */
template<typename T>
HashTableChain<T>::HashTableChain(size_t capacity): buckets(capacity), num_elts(0){}

template<typename T>
void HashTableChain<T>::insert(const T& val) {
    size_t idx = std::hash<T>{}(val);
    std::list<T>& l = buckets[idx % buckets.size()];
    typename std::list<T>::iterator it = std::find(l.begin(), l.end(), val);

    if (it == l.end()) {
        l.push_back(val);
        num_elts++;
        rehash();
    }
}

template<typename T>
void HashTableChain<T>::insert(T&& val) {
    size_t idx = std::hash<T>{}(val);
    std::list<T>& l = buckets[idx % buckets.size()];
    typename std::list<T>::iterator it = std::find(l.begin(), l.end(), val);

    if (it == l.end()) {
        l.push_back(std::move(val));
        num_elts++;
        rehash();
    }
}

template<typename T>
bool HashTableChain<T>::find(const T& val) const {
    size_t idx = std::hash<T>{}(val);
    const std::list<T>& l = buckets[idx % buckets.size()];
    typename std::list<T>::const_iterator it = std::find(l.begin(), l.end(), val);

    return it != l.end();
}

template<typename T>
void HashTableChain<T>::erase(const T& val) {
    size_t idx = std::hash<T>{}(val);
    std::list<T>& l = buckets[idx % buckets.size()];
    typename std::list<T>::iterator it = std::find(l.begin(), l.end(), val);
    
    if (it == l.end()) return;

    l.erase(it);
    num_elts--;
}

template<typename T>
size_t HashTableChain<T>::size() const {
    return num_elts;
}

template<typename T>
void HashTableChain<T>::rehash() {
    double load_factor = (double) num_elts / buckets.size();

    // load_factor threshold = 0.75
    if (load_factor < 0.75) return;

    std::vector<std::list<T>> new_buckets(buckets.size() * 2);
    for (auto& l: buckets) {
        if (l.empty()) continue;
        auto it = l.begin();

        while (it != l.end()) {
            size_t new_idx = std::hash<T>{}(*it) % new_buckets.size();
            new_buckets[new_idx].push_back(std::move(*it));
            it++;
        }
    }

    buckets = std::move(new_buckets);

}


/*
 * HashTable Open Addressing Implementation
 */
template<typename T>
HashTableOpenAddressing<T>::HashTableOpenAddressing(): table(16, Node{T{}, State::EMPTY}), num_elts(0) {}

template<typename T>
void HashTableOpenAddressing<T>::insert(const T& val) {
    // To avoid infinite loop, ensure that table size is even & step size is odd
    size_t hash = std::hash<T>{}(val);
    size_t idx = hash % table.size();
    size_t step = (hash >> 3) | 1;
    bool deleted_slot_found = false; 
    size_t deleted_slot_idx = -1;

    for (size_t i = 0; i < table.size(); i++) {
        State s = table[idx].state;

        if (s == State::EMPTY) {
            if (deleted_slot_found) {
                table[deleted_slot_idx] = Node {val, State::OCCUPIED};
            }
            else {
                table[idx] = Node {val, State::OCCUPIED};
            }

            num_elts++;
            rehash();
            break;
        }
        else if (s == State::DELETED) {
            deleted_slot_found = true;
            deleted_slot_idx = idx;
        }
        else {
            if (table[idx].key == val) break; 
        }

        idx = (idx + step) % table.size();
    }  
}

template<typename T>
void HashTableOpenAddressing<T>::insert(T&& val) {
    // To avoid infinite loop, ensure that table size is even & step size is odd
    size_t hash = std::hash<T>{}(val);
    size_t idx = hash % table.size();
    size_t step = (hash >> 3) | 1;
    bool deleted_slot_found = false; 
    size_t deleted_slot_idx = -1;

    for (size_t i = 0; i < table.size(); i++) {
        State s = table[idx].state;

        if (s == State::EMPTY) {
            if (deleted_slot_found) {
                table[deleted_slot_idx] = Node {std::move(val), State::OCCUPIED};
            }
            else {
                table[idx] = Node {std::move(val), State::OCCUPIED};
            }

            num_elts++;
            rehash();
            break;
        }
        else if (s == State::DELETED) {
            deleted_slot_found = true;
            deleted_slot_idx = idx;
        }
        else {
            if (table[idx].key == val) break; 
        }

        idx = (idx + step) % table.size();
    }  
}


template<typename T>
bool HashTableOpenAddressing<T>::find(const T& val) const {
    size_t hash = std::hash<T>{}(val);
    size_t idx = hash % table.size();
    size_t step = (hash >> 3) | 1;

    for (size_t i=0; i<table.size(); i++) {
        State s = table[idx].state;

        if (s == State::EMPTY) return false;
        else if (s == State::OCCUPIED && table[idx].key == val) return true; 

        idx = (idx + step) % table.size();
    }

    return false;
}

template<typename T>
void HashTableOpenAddressing<T>::erase(const T& val) {
    size_t hash = std::hash<T>{}(val);
    size_t idx = hash % table.size();
    size_t step = (hash >> 3) | 1;
    
    for (size_t i=0; i<table.size(); i++) {
        State s = table[idx].state;

        if (s == State::EMPTY) return;
        else if (s == State::OCCUPIED && table[idx].key == val) {
            table[idx].state = State::DELETED;
            num_elts--;
            return;
        }

        idx = (idx+step) % table.size();
    }
}

template<typename T>
size_t HashTableOpenAddressing<T>::size() const {
    return num_elts;
}

template<typename T>
void HashTableOpenAddressing<T>::rehash() {
    double load_factor = (double) num_elts / table.size();

    if (load_factor < 0.5) return;

    std::vector<Node> new_table(table.size() * 2, Node{T{}, State::EMPTY});

    // There is no "DELETED" State Node in new_table
    for (Node& n : table) {
        if (n.state == State::OCCUPIED) {
            size_t hash = std::hash<T>{}(n.key);
            size_t idx = hash % new_table.size();
            size_t step = (hash >> 3) | 1;

            for (size_t i=0; i<new_table.size(); i++) {
                State s = new_table[idx].state;

                if (s == State::EMPTY) {
                    new_table[idx] = Node {std::move(n.key), State::OCCUPIED};
                    break;
                }

                idx = (idx + step) % new_table.size();
            }
        }
    }

    table = std::move(new_table);
}






