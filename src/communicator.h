/**
 * @file communicator.h
 * @brief Объявление класса сетевого взаимодействия.
 */

#pragma once

#include "credentials.h"
#include "types.h"

#include <netinet/in.h>

#include <cstddef>
#include <cstdint>
#include <string>

/**
 * @brief Обеспечивает взаимодействие с сервером.
 * @details Управляет TCP-соединением, аутентификацией SHA-224 и обменом векторами uint16_t.
 */
class Communicator {
public:
    /**
     * @brief Создает и настраивает сетевой сокет.
     * @param address IPv4-адрес сервера.
     * @param port TCP-порт сервера.
     * @throws NetworkError Ошибка адреса или настройки сокета.
     */
    Communicator(const std::string& address, uint16_t port);
    /**
     * @brief Закрывает сетевой сокет.
     */
    ~Communicator();
    /**
     * @brief Запрещает копирование объекта.
     */
    Communicator(const Communicator&) = delete;
    /**
     * @brief Запрещает копирующее присваивание.
     * @return Ссылка на объект (операция удалена).
     */
    Communicator& operator=(const Communicator&) = delete;

    /**
     * @brief Выполняет подключение, аутентификацию и обмен данными.
     * @param credentials Учетные данные пользователя.
     * @param vectors Исходные векторы.
     * @return Результаты вычислений сервера.
     * @throws NetworkError Ошибка соединения или обмена.
     * @throws AuthError Сервер отклонил аутентификацию.
     */
    Results exchange(const Credentials& credentials, const Vectors& vectors);

    /**
     * @brief Генерирует случайную 64-битную соль.
     * @return Строка из 16 шестнадцатеричных символов.
     */
    static std::string makeSalt();
    /**
     * @brief Вычисляет SHA-224 от объединения соли и пароля.
     * @param salt Соль в шестнадцатеричном представлении.
     * @param password Пароль пользователя.
     * @return Хеш из 56 шестнадцатеричных символов.
     */
    static std::string makeHash(const std::string& salt,
                                const std::string& password);

private:
    /**
     * @brief Сетевая адресная структура сервера.
     */
    sockaddr_in server;
    /**
     * @brief Дескриптор TCP-сокета.
     */
    int socketFd;

    /**
     * @brief Устанавливает TCP-соединение.
     * @throws NetworkError Ошибка подключения.
     */
    void connect();
    /**
     * @brief Выполняет аутентификацию на сервере.
     * @param credentials Логин и пароль пользователя.
     * @throws AuthError Сервер отклонил аутентификацию.
     * @throws NetworkError Ошибка сетевого обмена.
     */
    void authenticate(const Credentials& credentials);
    /**
     * @brief Передает векторы и принимает результаты.
     * @param vectors Коллекция исходных векторов.
     * @return Полученные результаты.
     * @throws NetworkError Ошибка передачи или приема.
     */
    Results process(const Vectors& vectors);
    /**
     * @brief Передает блок данных через сокет.
     * @param data Адрес передаваемых данных.
     * @param size Размер блока в байтах.
     * @param where Название вызывающего метода.
     * @throws NetworkError Неполная передача или ошибка.
     */
    void sendBytes(const void* data, std::size_t size, const char* where);
    /**
     * @brief Принимает блок данных заданного размера.
     * @param data Адрес приемного буфера.
     * @param size Ожидаемое количество байтов.
     * @param where Название вызывающего метода.
     * @throws NetworkError Неполный прием или ошибка.
     */
    void receiveBytes(void* data, std::size_t size, const char* where);
    /**
     * @brief Принимает текстовый ответ сервера.
     * @param where Название вызывающего метода.
     * @return Полученный текст.
     * @throws NetworkError Ошибка приема или закрытие соединения.
     */
    std::string receiveText(const char* where);
    /**
     * @brief Формирует текстовое представление адреса сервера.
     * @return IPv4-адрес и номер порта.
     */
    std::string serverName() const;
};
