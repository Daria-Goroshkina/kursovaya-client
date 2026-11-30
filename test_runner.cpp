#include <iostream>

void run_test_interface();
void run_test_reader();
void run_test_crypto();

int main() {
    std::cout << "Запуск модульных тестов...\n";
    run_test_interface();
    run_test_reader();
    run_test_crypto();
    std::cout << "Все модули успешно протестированы!\n";
    return 0;
}
