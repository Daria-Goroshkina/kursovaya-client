#include <cassert>
#include <iostream>
#include "../interface.h"

void run_test_interface() {
    Interface ui;

    // T01: Справка (-h)
    Params p1;
    char* argv1[] = {(char*)"client", (char*)"-h"};
    assert(ui.parseArgs(2, argv1, p1) == false);

    // T02: Корректные обязательные параметры (-i, -o)
    Params p2;
    char* argv2[] = {(char*)"client", (char*)"-i", (char*)"in.txt", (char*)"-o", (char*)"out.bin"};
    assert(ui.parseArgs(5, argv2, p2) == true);
    assert(p2.inFile == "in.txt");
    assert(p2.outFile == "out.bin");

    // T03: Отсутствие обязательного -o
    Params p3;
    char* argv3[] = {(char*)"client", (char*)"-i", (char*)"in.txt"};
    assert(ui.parseArgs(3, argv3, p3) == false);

    // T04: Параметр -u (логин)
    Params p4;
    char* argv4[] = {(char*)"client", (char*)"-i", (char*)"in.txt", (char*)"-o", (char*)"out.bin", (char*)"-u", (char*)"daria"};
    assert(ui.parseArgs(7, argv4, p4) == true);
    assert(p4.login == "daria");

    // T05: Параметр -p (порт)
    Params p5;
    char* argv5[] = {(char*)"client", (char*)"-i", (char*)"in.txt", (char*)"-o", (char*)"out.bin", (char*)"-p", (char*)"8080"};
    assert(ui.parseArgs(7, argv5, p5) == true);
    assert(p5.port == 8080);

    std::cout << "[OK] Модуль Interface: 5/5 тестов пройдены\n";
}
