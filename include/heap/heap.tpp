#pragma once

#include "heap.hpp"
#include <utility>

template<typename T, typename Compare>
Heap<T, Compare>::Heap() {
    data_.reserve(INIT_SIZE);
}

template<typename T, typename Compare>
Heap<T, Compare>::Heap(std::vector<T> vec) {
    data_ = std::move(vec);
    if (data_.empty()) return;

    int last_p_idx = data_.size() / 2 - 1;
    for (int i = last_p_idx; i>=0; i--) sift_down(i);
}

template<typename T, typename Compare>
Heap<T, Compare>::Heap(Heap&& other) noexcept {
    data_ = std::move(other.data_);
    cmp = std::move(other.cmp);
}

template<typename T, typename Compare>
Heap<T, Compare>& Heap<T, Compare>::operator=(Heap&& other) {
    if (this != &other) {
        data_ = std::move(other.data_);
        cmp = std::move(other.cmp);
    }

    return *this;
}

template<typename T, typename Compare>
bool Heap<T, Compare>::empty() const {
    return data_.empty();
}

template<typename T, typename Compare>
void Heap<T, Compare>::insert(const T& val) {
    data_.push_back(val);     
    sift_up(data_.size()-1);
}

template<typename T, typename Compare>
void Heap<T, Compare>::insert(T&& val) {
    data_.push_back(std::move(val));     
    sift_up(data_.size()-1);
}

template<typename T, typename Compare>
T Heap<T, Compare>::pop() {
    if (data_.empty()) return T{};

    T ret = data_.front();
    std::swap(data_.front(), data_.back());
    data_.pop_back();
    
    sift_down(0);
    return ret;
}

template<typename T, typename Compare>
const T& Heap<T, Compare>::top() const {
    return data_.front(); 
}



template<typename T, typename Compare>
void Heap<T, Compare>::sift_up(int idx) {
    if (idx == 0) return;

    int p_idx = (idx - 1) / 2;
    const T& p_val = data_[p_idx];
    const T& val = data_[idx];

    if (cmp(p_val, val)) {
        std::swap(data_[idx], data_[p_idx]);
        sift_up(p_idx);
    }
}

template<typename T, typename Compare>
void Heap<T, Compare>::sift_down(int idx) {
    const T& val = data_[idx];
    int left_child_idx = 2 * idx + 1;
    int right_child_idx = 2 * idx + 2;
    int sz = data_.size();
    
    if (sz - 1 < left_child_idx) return;
    else if (sz - 1 < right_child_idx) {
        const T& left_child_val = data_[left_child_idx];
        if (cmp(val, left_child_val)) {
            std::swap(data_[idx], data_[left_child_idx]);
            sift_down(left_child_idx);
        }
    }
    else {
        const T& left_child_val = data_[left_child_idx];
        const T& right_child_val = data_[right_child_idx];

        if (cmp(val, left_child_val) && cmp(right_child_val, left_child_val)) {
            std::swap(data_[idx], data_[left_child_idx]);
            sift_down(left_child_idx);
        }
        else if (cmp(val, right_child_val) && cmp(left_child_val, right_child_val)) {
            std::swap(data_[idx], data_[right_child_idx]);
            sift_down(right_child_idx);
        }
    }
}

template<typename T, typename Compare>
void sift_down_helper(std::vector<T>& arr, int sz, int idx, Compare cmp) {
    const T& val = arr[idx];
    int left_child_idx = 2 * idx + 1;
    int right_child_idx = 2 * idx + 2;
    
    if (sz - 1 < left_child_idx) return;
    else if (sz - 1 < right_child_idx) {
        const T& left_child_val = arr[left_child_idx];
        if (cmp(val, left_child_val)) {
            std::swap(arr[idx], arr[left_child_idx]);
            sift_down_helper(arr, sz, left_child_idx, cmp);
        }
    }
    else {
        const T& left_child_val = arr[left_child_idx];
        const T& right_child_val = arr[right_child_idx];

        if (cmp(val, left_child_val) && cmp(right_child_val, left_child_val)) {
            std::swap(arr[idx], arr[left_child_idx]);
            sift_down_helper(arr, sz, left_child_idx, cmp);
        }
        else if (cmp(val, right_child_val) && cmp(left_child_val, right_child_val)) {
            std::swap(arr[idx], arr[right_child_idx]);
            sift_down_helper(arr, sz, right_child_idx, cmp);
        }
    }

     
}

template<typename T, typename Compare>
void heapsort(std::vector<T>& vec, Compare cmp) {
    if (vec.empty()) return;

    // Heapify
    int last_p_idx = vec.size() / 2 - 1;
    for (int i = last_p_idx; i>=0; i--) sift_down_helper(vec, vec.size(), i, cmp);

    // Sorting
    int sz = vec.size();
    while (sz > 1) {
        std::swap(vec.front(), vec[sz-1]);
        sz--;
        sift_down_helper(vec, sz, 0, cmp);
    }
}

