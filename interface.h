/**
 * @file interface.h
 * @brief Модуль разбора параметров командной строки.
 */
#pragma once
#include <string>

/**
 * @struct Params
 * @brief Структура для хранения параметров командной строки.
 */
struct Params {
    std::string host = "127.0.0.1"; ///< Сетевой адрес сервера
    int port = 33333;               ///< Порт сервера
    std::string inFile = "";        ///< Имя файла с исходными данными
    std::string outFile = "";       ///< Имя файла для сохранения результатов
    std::string login = "user";     ///< Логин клиента
    std::string password = "pass";  ///< Пароль клиента
};

/**
 * @class Interface
 * @brief Класс для работы с интерфейсом командной строки.
 */
class Interface {
public:
    /**
     * @brief Разбор аргументов командной строки.
     * @param argc Количество аргументов.
     * @param argv Массив аргументов.
     * @param params Структура для сохранения результатов.
     * @return true, если разбор успешен, иначе false.
     */
    bool parseArgs(int argc, char* argv[], Params& params);

    /**
     * @brief Вывод справки по использованию программы.
     */
    void printHelp();
};
