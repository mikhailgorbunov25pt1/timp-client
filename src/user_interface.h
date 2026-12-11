/**
 * @file user_interface.h
 * @brief Интерфейс командной строки.
 */

#pragma once

#include <boost/program_options.hpp>
#include <cstdint>
#include <string>

/**
 * @brief Параметры командной строки.
 * @details Содержит настройки соединения и пути к файлам.
 */
struct Params {
    /**
     * @brief IPv4-адрес сервера.
     */
    std::string address;
    /**
     * @brief TCP-порт сервера.
     */
    uint16_t port;
    /**
     * @brief Путь к исходным данным.
     */
    std::string inputFile;
    /**
     * @brief Путь к результатам.
     */
    std::string outputFile;
    /**
     * @brief Путь к учетным данным.
     */
    std::string configFile;
};

/**
 * @brief Управляет пользовательским интерфейсом.
 * @details Разбирает аргументы командной строки и организует последовательность работы клиента.
 */
class UserInterface {
public:
    /**
     * @brief Настраивает допустимые параметры командной строки.
     */
    UserInterface();
    /**
     * @brief Разбирает параметры запуска.
     * @param argc Количество аргументов.
     * @param argv Массив аргументов.
     * @return true для вычислений, false для вывода справки.
     * @throws InterfaceError Некорректные параметры запуска.
     */
    bool parse(int argc, const char* const* argv);
    /**
     * @brief Предоставляет разобранные параметры.
     * @return Константная ссылка на параметры.
     */
    const Params& params() const;
    /**
     * @brief Формирует справку о программе.
     * @return Текст справочного сообщения.
     */
    std::string help() const;
    /**
     * @brief Выполняет основной сценарий работы клиента.
     * @param argc Количество аргументов.
     * @param argv Массив аргументов.
     * @throws InterfaceError Ошибка параметров запуска.
     * @throws IOError Ошибка работы с файлами.
     * @throws NetworkError Ошибка сетевого обмена.
     * @throws AuthError Отказ аутентификации.
     */
    void run(int argc, const char* const* argv);

private:
    /**
     * @brief Описание допустимых параметров.
     */
    boost::program_options::options_description description;
    /**
     * @brief Результат разбора командной строки.
     */
    Params parsed;
};
