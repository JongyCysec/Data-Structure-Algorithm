#pragma once

#include <functional>
#include <vector>

template<typename T, typename Compare=std::less<T>>
class Heap {
public:
    Heap();
    Heap(std::vector<T> vec);
    ~Heap()= default;
    Heap(const Heap&) = delete;
    Heap& operator=(const Heap&) = delete;
    Heap(Heap&& other) noexcept;
    Heap& operator=(Heap&& other);

    // Basic Member Functions
    bool empty() const;
    void insert(const T& val);
    void insert(T&& val);
    T pop();
    const T& top() const;

private:
    Compare cmp;
    const int INIT_SIZE = 16;
    std::vector<T> data_;

    void sift_up(int idx);
    void sift_down(int idx);
};

template<typename T, typename Compare = std::less<T>>
void sift_down_helper(std::vector<T>& arr, int sz, int idx, Compare cmp = Compare{});

template<typename T, typename Compare = std::less<T>>
void heapsort(std::vector<T>& arr, Compare cmp = Compare{});

#include "heap.tpp"
