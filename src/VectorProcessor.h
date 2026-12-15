/**
 * @file VectorProcessor.h
 * @author Егизаров С.А.
 * @version 1.0
 * @date 15.12.2026
 * @brief Модуль математической обработки векторных данных.
 * @details Реализует вычисление среднего значения с saturating arithmetic
 *          для предотвращения целочисленного переполнения uint16_t.
 */
#pragma once
#include <cstdint>
#include <vector>
/**
 * @class VectorProcessor
 * @brief Процессор для выполнения операций над наборами числовых векторов.
 * @details Все операции безопасны относительно переполнения буферов и типов.
 *          Пустые векторы обрабатываются корректно без возбуждения исключений.
 */
class VectorProcessor
{
private:
    /**
     * @brief Считывает данные, отправленные клиентом
     * @param[in] sockfd номер сокета, через который передается вектор
     * @param[in] len длина сообщения от клиента
     * @return True если значения успешно считаны и переданы дальше
     */
    bool readExact(int sockfd, void* buf, std::size_t len);
    /**
     * @brief Передает данные обратно клиенту
     * @param[in] sockfd номер сокета, через который передается результат
     * @param[in] len длина сообщения клиенту
     * @return True если результат успешно передан клиенту
     */
    bool writeExact(int sockfd, const void* buf, std::size_t len);

public:
    /**
     * @brief Получает значение векторов от клиента
     * @param[in] sockfd номер сокета, через который передается вектор
     * @return Входной вектор значений типа uint16_t
     */
    std::vector<std::vector<uint16_t>> receiveVectors(int sockfd);
    /**
     * @brief Отправляет значение после вычислений
     * @param[in] sockfd номер сокета, через который передается результат,
     * @param[in] result результат вычислений среднего арифметического вектора
     * @return Среднее арифметическое
     */
    void sendResult(int sockfd, uint16_t result);
    /**
     * @brief Вычисляет среднее арифметическое элементов вектора.
     * @param[in] vec Входной вектор значений типа uint16_t.
     * @return Среднее значение, ограниченное диапазоном [0, 65535].
     * @details Для пустого вектора возвращает 0. Сумма накапливается в uint64_t.
     */
    uint16_t average(std::vector<uint16_t> vec);
    /**
     * @brief Обрабатывает переполнение вверх
     * @param[in] value элемент вектора
     * @return Значение вектора если переполнения нет, иначе верхнее занчение 65535
     */
    uint16_t saturate(uint32_t value);
};
