/**
 * @file Server.h
 * @author Егизаров С.А.
 * @version 1.0
 * @date 15.12.2026
 * @brief Центральный модул  программы.
 * @details Реализует связывание всех модулей программы, считывает аргументы
 * командной строки и управляет работой сервера.
 */
#pragma once
#include "Authenticator.h"
#include "ClientDB.h"
#include "Logger.h"
#include "UserInterface.h"
#include "VectorProcessor.h"

#include <string>
/**
 * @class Server
 * @brief Класс реализации сервера
 * @details Управляет основным слушающим сокетоми создает отдельные обработчики
 * 	для каждого клиента. Интегрирует все модули программы.
 */
class Server
{
private:
    int port; ///< Переменная для номера порта */
    ClientDB clientDB; 
    Logger logFile;
    UserInterface ui;
    Authenticator auth;
    VectorProcessor processor;
    int serverSocket; ///< Переменная для номера привязанного сокета */
    /**
     * @brief Считывает аргументы комстроки
     * @param[in] sockfd номер сокета
     * @param[in] out строковая переменная
     * @return True если значения успешно считаны и переданы дальше
     */
    bool readLine(int sockfd, std::string& out);
    bool writeLine(int sockfd, const std::string& msg);

public:
    Server(UserInterface& ui);
    /**
     * @brief Запускает сервер
     * @details бесконченый цикл обработки подключающихся к серверу клиентов
     */
    void start();
    /**
     * @brief Принимает входящее подключение от клиента 
     * @return дескриптор сокета клиента или -1 при ошибке
     */
    void acceptConnection();
};
