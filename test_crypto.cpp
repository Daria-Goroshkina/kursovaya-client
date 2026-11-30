#include <cassert>
#include <iostream>
#include "../crypto.h"

void run_test_crypto() {
    // T10: Хэш от "abc" (известное значение)
    std::string hash1 = sha1("abc");
    assert(hash1 == "a9993e364706816aba3e25717850c26c9cd0d89d");

    // T11: Хэш от пустой строки (известное значение)
    std::string hash2 = sha1("");
    assert(hash2 == "da39a3ee5e6b4b0d3255bfef95601890afd80709");

    // T12: Хэш от соли+пароля (проверка длины, SHA-1 всегда 40 символов)
    std::string salt = "4F9C429F5C6884DB726445BE";
    std::string pass = "SupErP@$$w0rd";
    std::string hash3 = sha1(salt + pass);
    assert(hash3.length() == 40);

    // T13: Хэш от другой строки (проверка уникальности)
    std::string hash4 = sha1("daria");
    assert(hash4 != hash1);

    std::cout << "[OK] Модуль Crypto: 4/4 теста пройдены\n";
}
