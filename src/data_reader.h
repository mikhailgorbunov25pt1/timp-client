/**
 * @file data_reader.h
 * @brief Объявление класса чтения исходных данных.
 */

#pragma once

#include "types.h"

#include <fstream>
#include <string>

/**
 * @brief Читает исходные данные.
 * @details Проверяет структуру текстового файла, размеры векторов и диапазон элементов uint16_t.
 */
class DataReader {
public:
    /**
     * @brief Открывает входной файл.
     * @param path Путь к файлу.
     * @throws IOError Невозможно открыть файл.
     */
    explicit DataReader(const std::string& path);
    /**
     * @brief Читает коллекцию векторов.
     * @return Векторы исходных данных.
     * @throws IOError Нарушение формата входных данных.
     */
    Vectors read();

private:
    /**
     * @brief Путь к входному файлу.
     */
    std::string path;
    /**
     * @brief Поток чтения исходных данных.
     */
    std::ifstream file;

    /**
     * @brief Читает и проверяет целое число.
     * @param min Минимальное допустимое значение.
     * @param max Максимальное допустимое значение.
     * @param what Назначение читаемого числа.
     * @return Проверенное значение.
     * @throws IOError Число отсутствует или некорректно.
     */
    unsigned long long readNumber(unsigned long long min,
                                  unsigned long long max,
                                  const std::string& what);
};
