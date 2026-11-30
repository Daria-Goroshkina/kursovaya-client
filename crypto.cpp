#include "crypto.h"
#include <openssl/sha.h>
#include <cstdio>

std::string sha1(const std::string& data) {
    unsigned char hash[SHA_DIGEST_LENGTH];
    SHA1(reinterpret_cast<const unsigned char*>(data.c_str()), data.size(), hash);
    char buf[41];
    for (int i = 0; i < SHA_DIGEST_LENGTH; i++) sprintf(buf + (i * 2), "%02x", hash[i]);
    return std::string(buf);
}
