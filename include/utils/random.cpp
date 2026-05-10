#include "random.hpp"
#include <random>
#include <chrono>

int genRandomInt(int start, int end) {
    unsigned seed = std::chrono::steady_clock::now().time_since_epoch().count();
    std::mt19937 gen(seed);
    std::uniform_int_distribution<int> dis(start, end);
    return dis(gen);
}

std::vector<int> genRandomIntVec(int start, int end, int count) {
    if (count <= 0) return {};

    unsigned seed = std::chrono::steady_clock::now().time_since_epoch().count();
    std::mt19937 gen(seed);
    std::uniform_int_distribution<int> dis(start, end);

    std::vector<int> result(count);
    for (int i = 0; i < count; ++i) {
        result[i] = dis(gen);
    }

    return result;
}
