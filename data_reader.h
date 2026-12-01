/**
 * @file data_reader.h
 * @brief Модуль чтения векторов из текстового файла.
 */
#pragma once
#include <string>
#include <vector>

/**
 * @brief Читает векторы из текстового файла.
 * @param filename Имя файла.
 * @return Вектор векторов чисел типа float.
 * @throws std::runtime_error Если файл не открыт или данные некорректны.
 */
std::vector<std::vector<float>> readData(const std::string& filename);
