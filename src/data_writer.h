/**
 * @file data_writer.h
 * @brief Объявление класса записи результатов.
 */

#pragma once

#include "types.h"

#include <fstream>
#include <string>

/**
 * @brief Записывает результаты вычислений.
 * @details Сохраняет количество результатов и их значения в текстовом формате.
 */
class DataWriter {
public:
    /**
     * @brief Открывает выходной файл.
     * @param path Путь к файлу результатов.
     * @throws IOError Невозможно открыть файл.
     */
    explicit DataWriter(const std::string& path);
    /**
     * @brief Сохраняет результаты вычислений.
     * @param results Коллекция результатов.
     * @throws IOError Ошибка записи данных.
     */
    void write(const Results& results);

private:
    /**
     * @brief Путь к выходному файлу.
     */
    std::string path;
    /**
     * @brief Поток записи результатов.
     */
    std::ofstream file;
};
