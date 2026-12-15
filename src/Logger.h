/**
 * @file Logger.h
 * @author Егизаров С.А.
 * @version 1.0
 * @date 15.12.2026
 * @brief Подсистема журналирования событий сервера.
 * @details Обеспечивает потокобезопасную запись сообщений различных уровней
 *          важности в текстовый файл. Гарантирует устойчивость к ошибкам I/O.
 */
#pragma once
#include <fstream>
#include <string>
/**
 * @enum Severity
 * @brief Уровни важности логов.
 */
enum class Severity {
    INFO,       ///< Информационное сообщение
    WARNING,    ///< Предупреждение о потенциальной проблеме
    CRITICAL    ///< Критическая ошибка, требующая внимания
};
/**
 * @class Logger
 * @brief Класс для записи событий в журнал работы программы.
 * @details Автоматически создает файл при первом обращении. 
 *          Не выбрасывает исключений при невозможности записи.
 */
class Logger
{
private:
    std::string logFile;  ///< Полный путь к целевому лог-файлу
    std::ofstream fileStream; 

public:
    /**
     * @brief Создает экземпляр логгера, привязанный к указанному файлу.
     * @param[in] path Путь к файлу журнала.
     */
    Logger(std::string file);
    ~Logger();
    /**
     * @brief Записывает сообщение в журнал.
     * @param[in] message Текст сообщения.
     * @param[in] level Уровень важности события.
     * @details Формат записи: [TIMESTAMP] [LEVEL] MESSAGE
     */
    void log(std::string message, Severity severity);
};

