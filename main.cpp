
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include "interface.h"
#include "data_reader.h"
#include "crypto.h"

using namespace std;

void writeResult(const string& filename, const vector<float>& results) {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) throw runtime_error("Write error");
    uint32_t count = results.size();
    file.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (float val : results) file.write(reinterpret_cast<const char*>(&val), sizeof(val));
}

void sendAll(int sock, const void* data, size_t len) {
    const char* ptr = static_cast<const char*>(data);
    while (len > 0) {
        ssize_t sent = send(sock, ptr, len, 0);
        if (sent <= 0) throw runtime_error("Send error");
        ptr += sent; len -= sent;
    }
}

void recvAll(int sock, void* data, size_t len) {
    char* ptr = static_cast<char*>(data);
    while (len > 0) {
        ssize_t recvd = recv(sock, ptr, len, 0);
        if (recvd <= 0) throw runtime_error("Recv error");
        ptr += recvd; len -= recvd;
    }
}

int main(int argc, char* argv[]) {
    try {
        Interface ui;
        Params p;
        if (!ui.parseArgs(argc, argv, p)) {
            ui.printHelp();
            return 1;
        }

        auto data = readData(p.inFile);

        int sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) throw runtime_error("Socket error");

        sockaddr_in serverAddr{};
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(p.port);
        inet_pton(AF_INET, p.host.c_str(), &serverAddr.sin_addr);

        if (connect(sock, (sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) throw runtime_error("Connect error");

        uint32_t loginLen = p.login.size();
        sendAll(sock, &loginLen, sizeof(loginLen));
        sendAll(sock, p.login.c_str(), loginLen);

        uint32_t saltLen;
        recvAll(sock, &saltLen, sizeof(saltLen));
        string salt(saltLen, '\0');
        recvAll(sock, &salt[0], saltLen);

        string hash = sha1(salt + p.password);
        uint32_t hashLen = hash.size();
        sendAll(sock, &hashLen, sizeof(hashLen));
        sendAll(sock, hash.c_str(), hashLen);

        char status[4];
        recvAll(sock, status, 3);
        if (string(status, 3) != "OK") throw runtime_error("Auth error");

        vector<float> results;
        results.reserve(data.size());

        for (const auto& vec : data) {
            uint32_t vecSize = vec.size();
            sendAll(sock, &vecSize, sizeof(vecSize));
            sendAll(sock, vec.data(), vecSize * sizeof(float));
            float res;
            recvAll(sock, &res, sizeof(float));
            results.push_back(res);
        }

        close(sock);
        writeResult(p.outFile, results);

    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}
