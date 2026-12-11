/**
 * @file credentials.h
 * @brief Структура и функции загрузки учетных данных.
 */

#pragma once

#include <string>

/**
 * @brief Учетные данные пользователя.
 * @details Хранит логин и пароль для аутентификации.
 */
struct Credentials {
    /**
     * @brief Логин пользователя.
     */
    std::string login;
    /**
     * @brief Пароль пользователя.
     */
    std::string password;
};

/**
 * @brief Загружает учетные данные из файла.
 * @param path Путь к файлу формата LOGIN:PASSWORD.
 * @return Прочитанные логин и пароль.
 * @throws IOError Ошибка открытия или формата файла.
 */
Credentials loadCredentials(const std::string& path);
