/**
 * @file crypto.h
 * @brief Модуль хэширования SHA-1.
 */
#pragma once
#include <string>

/**
 * @brief Вычисляет SHA-1 хэш от строки.
 * @param data Входная строка.
 * @return Хэш в виде шестнадцатеричной строки.
 */
std::string sha1(const std::string& data);
