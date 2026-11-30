#include <cassert>
#include <iostream>
#include <fstream>
#include "../data_reader.h"

void run_test_reader() {
    // T06: Чтение корректного файла (1 вектор)
    std::ofstream out1("test1.txt");
    out1 << "1\n2 1.5 2.5\n";
    out1.close();
    auto data1 = readData("test1.txt");
    assert(data1.size() == 1);
    assert(data1[0].size() == 2);
    assert(data1[0][0] == 1.5f);
    std::remove("test1.txt");

    // T07: Чтение файла с несколькими векторами
    std::ofstream out2("test2.txt");
    out2 << "2\n3 1.0 2.0 3.0\n1 4.0\n";
    out2.close();
    auto data2 = readData("test2.txt");
    assert(data2.size() == 2);
    assert(data2[0].size() == 3);
    assert(data2[1].size() == 1);
    std::remove("test2.txt");

    // T08: Обработка отсутствующего файла
    bool caught1 = false;
    try { readData("no_such_file.txt"); } 
    catch (const std::runtime_error&) { caught1 = true; }
    assert(caught1);

    // T09: Обработка пустого файла
    std::ofstream out3("empty.txt");
    out3.close();
    bool caught2 = false;
    try { readData("empty.txt"); } 
    catch (const std::runtime_error&) { caught2 = true; }
    assert(caught2);
    std::remove("empty.txt");

    std::cout << "[OK] Модуль DataReader: 4/4 теста пройдены\n";
}
