/**
 * @file errors.h
 * @brief Иерархия исключений сетевого клиента.
 */

#pragma once

#include <stdexcept>
#include <string>

/**
 * @brief Базовое исключение клиента.
 * @details Содержит категорию, место и описание ошибки.
 */
class ClientError : public std::runtime_error {
public:
    /**
     * @brief Формирует диагностическое сообщение.
     * @param kind Категория ошибки.
     * @param where Место возникновения ошибки.
     * @param what Описание причины.
     */
    ClientError(const std::string& kind, const std::string& where,
                const std::string& what)
        : std::runtime_error(kind + " error in " + where + ": " + what)
    {
    }
};

/**
 * @brief Ошибка пользовательского интерфейса.
 * @details Используется для передачи диагностической информации.
 */
class InterfaceError : public ClientError {
public:
    /**
     * @brief Создает исключение соответствующей категории.
     * @param where Место возникновения ошибки.
     * @param what Описание причины.
     */
    InterfaceError(const std::string& where, const std::string& what)
        : ClientError("Interface", where, what)
    {
    }
};

/**
 * @brief Ошибка чтения или записи файлов.
 * @details Используется для передачи диагностической информации.
 */
class IOError : public ClientError {
public:
    /**
     * @brief Создает исключение соответствующей категории.
     * @param where Место возникновения ошибки.
     * @param what Описание причины.
     */
    IOError(const std::string& where, const std::string& what)
        : ClientError("I/O", where, what)
    {
    }
};

/**
 * @brief Ошибка сетевого взаимодействия.
 * @details Используется для передачи диагностической информации.
 */
class NetworkError : public ClientError {
public:
    /**
     * @brief Создает исключение соответствующей категории.
     * @param where Место возникновения ошибки.
     * @param what Описание причины.
     */
    NetworkError(const std::string& where, const std::string& what)
        : ClientError("Network", where, what)
    {
    }
};

/**
 * @brief Ошибка аутентификации.
 * @details Используется для передачи диагностической информации.
 */
class AuthError : public ClientError {
public:
    /**
     * @brief Создает исключение соответствующей категории.
     * @param where Место возникновения ошибки.
     * @param what Описание причины.
     */
    AuthError(const std::string& where, const std::string& what)
        : ClientError("Authentication", where, what)
    {
    }
};
