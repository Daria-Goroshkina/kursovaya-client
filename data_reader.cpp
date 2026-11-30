#include "data_reader.h"
#include <fstream>
#include <stdexcept>

std::vector<std::vector<float>> readData(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) throw std::runtime_error("File error");
    int count;
    if (!(file >> count)) throw std::runtime_error("Read error");
    std::vector<std::vector<float>> data(count);
    for (int i = 0; i < count; ++i) {
        int size;
        file >> size;
        data[i].resize(size);
        for (int j = 0; j < size; ++j) {
            file >> data[i][j];
        }
    }
    return data;
}
