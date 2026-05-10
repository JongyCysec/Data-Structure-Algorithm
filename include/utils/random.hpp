#pragma once

#include <vector>

int genRandomInt(int start, int end);

/**
 * @brief 지정된 범위와 개수의 랜덤 정수 벡터를 생성합니다.
 * @param start 시작 값 (포함)
 * @param end 종료 값 (포함)
 * @param count 생성할 원소 개수
 * @return std::vector<int> 생성된 난수 벡터
 */
std::vector<int> genRandomIntVec(int start, int end, int count);
