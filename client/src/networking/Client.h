//
// Created by trinity on 26/12/2024.
//

#ifndef CLIENT_H
#define CLIENT_H

#include <string>

class Client {
    const int buff_max = 80;
public:
    void run(const std::string& ip, int port);
private:
    void chat(int sockfd);
};

#endif //CLIENT_H
