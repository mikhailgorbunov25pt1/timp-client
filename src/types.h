/**
 * @file types.h
 * @brief Типы данных варианта 25.
 */

#pragma once

#include <cstdint>
#include <vector>

/**
 * @brief Беззнаковый 16-битный элемент вектора.
 */
using Value = uint16_t;
/**
 * @brief Вектор исходных значений.
 */
using Vector = std::vector<Value>;
/**
 * @brief Коллекция исходных векторов.
 */
using Vectors = std::vector<Vector>;
/**
 * @brief Коллекция результатов вычислений.
 */
using Results = std::vector<Value>;
