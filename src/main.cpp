/**
 * @file main.cpp
 * @brief Точка входа сетевого клиента.
 */

#include "user_interface.h"

#include <exception>
#include <iostream>

/**
 * @brief Точка входа программы.
 * @param argc Количество аргументов.
 * @param argv Массив аргументов командной строки.
 * @return 0 при успехе, 1 при обработанном исключении.
 */
int main(int argc, char** argv)
{
    try {
        UserInterface().run(argc, argv);
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
