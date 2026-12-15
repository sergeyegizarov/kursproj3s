/**
 * @file UserInterface.h
 * @author Егизаров С.А.
 * @version 1.0
 * @date 15.12.2026
 * @copyright IBST PSU
 * @brief Модуль пользовательского интерфейса командной строки сервера.
 * @details Отвечает за разбор параметров запуска (--port, --db, --log),
 *          валидацию входных данных и предоставление доступа к конфигурации
 *          для остальных модулей системы.
 */
#pragma once
#include <string>
/**
 * @class UserInterface
 * @brief Класс управления параметрами командной строки серверного приложения.
 * @details Хранит конфигурацию порта, путей к базе данных и лог-файлу.
 *          Реализует парсинг аргументов argc/argv.
 */
class UserInterface
{
private:
    int port;           ///< Порт для прослушивания соединений (по умолчанию 33333)
    std::string dbFile; ///< Путь к файлу базы аутентификации
    std::string logFile;///< Путь к файлу журнала работы сервера

public:
    /**
    * @brief Конструктор по умолчанию. Инициализирует значения параметрами по умолчанию.
    */
    UserInterface();
    /**
    * @brief Разбор параметров командной строки.
    * @param[in] argc Количество аргументов из main().
    * @param[in] argv Массив строк аргументов из main().
    * @throw std::exception При некорректном формате аргументов или недопустимом порте.
    */
    void readArgs(int argc, char** argv);
    /** @brief Выводит справку по использованию сервера */
    void showHelp();
    /** @brief Получает путь к файлу БД. @return Строка с путем к vcalc.conf. */
    std::string getDbFile() const;
    /** @brief Получает путь к лог-файлу. @return Строка с путем к vcalc.log. */
    std::string getLogFile() const;
    /** @brief Получает номер порта сервера. @return Целочисленное значение порта. */
    int getPort() const;
};
