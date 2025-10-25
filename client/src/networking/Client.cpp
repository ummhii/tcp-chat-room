//
// Created by trinity on 26/12/2024.
//

#include "Client.h"

#include <iostream>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <netinet/in.h>
#include <cstring>
#include <arpa/inet.h>

void Client::chat(const int sockfd) {
    std::string name;

    std::cout << "enter username: ";
    std::cin >> name;

    while (true) {
        char buff[buff_max];
        std::cout << "enter text: ";
        std::cin.getline(buff, static_cast<std::streamsize>(sizeof(buff)));
        if (write(sockfd, buff, sizeof(buff)) == -1) {
            std::cout << "[Error] failed to send data to server, closing connection...\n";
            break;
        }

        if ((std::strncmp(buff, "exit", 4)) == 0) {
            std::cout << "session ended by client\n";
            break;
        }

        bzero(buff, sizeof(buff));
    }
}

void Client::run(const std::string& ip, const int port) {
    const int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        std::cout << "[Error] failed to created socket\n";
        return;
    }

    sockaddr_in server_addr{};

    bzero(&server_addr, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(ip.c_str());
    server_addr.sin_port = htons(port);

    if (connect(sockfd, reinterpret_cast<sockaddr *>(&server_addr), sizeof(server_addr)) != 0) {
        std::cout << "[Error] failed to connect to server... \n";
        return;
    }
    std::cout << "connected to server at: " << ip << ":" << port << '\n';
    chat(sockfd);
    close(sockfd);
}
