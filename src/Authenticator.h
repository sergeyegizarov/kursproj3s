/**
 * @file Authenticator.h
 * @author Егизаров С.А.
 * @version 1.0
 * @date 15.12.2026
 * @brief Криптографический модуль аутентификации.
 * @details Реализует схемы на основе хеш-функций (MD5/SHA) с использованием соли.
 *          Соответствует требованиям методички п. 3.3.4.
 */
#pragma once
#include <cstdint>
#include <string>
/**
 * @class Authenticator
 * @brief Класс реализации протокола аутентификации клиента.
 * @details Генерирует случайную соль, форматирует её в HEX-строку фиксированной длины
 *          и выполняет верификацию хешей с защитой от timing-атак.
 */
class Authenticator
{
public:
    /**
     * @brief Сгенерировать криптографически стойкую соль.
     * @return 64-битное случайное число, отличное от нуля.
     */
    uint64_t generateSalt();
    /**
     * @brief Преобразовать соль в HEX-строку длиной ровно 16 символов.
     * @param[in] salt Числовое значение соли.
     * @return Строка вида "00000000000000FF" с ведущими нулями.
     */
    std::string formatSalt16(uint64_t salt);
    /**
     * @brief Вычислить MD5-хеш от конкатенации соли и пароля.
     * @param[in] salt16 Соль в HEX-формате.
     * @param[in] password Пароль в открытом виде.
     * @return HEX-строка хеша длиной 32 символа.
     */
    std::string computeMD5Hash(std::string salt16, std::string password);
    /**
     * @brief Верифицировать соответствие пароля предъявленному хешу.
     * @param[in] salt16 Соль, использованная при формировании хеша.
     * @param[in] password Проверяемый пароль.
     * @param[in] expectedHash Ожидаемое значение хеша от клиента.
     * @return true если хеши совпадают, false в противном случае.
     */
    bool verifyHash(std::string salt16, std::string password, std::string storedHash);
};
