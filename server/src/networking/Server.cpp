#include "Server.h"

#include <cstring>
#include <iostream>
#include <unistd.h>
#include <sys/socket.h>
#include <thread>
#include <memory>

#define BUFF_MAX 80;
#define CLI_MAX 5;

void Server::chat(const std::shared_ptr<client_t>& cli) {
    while (true) {
        char buff[80];

        read(cli->connfd, buff, sizeof(buff));

        if ((std::strncmp(buff, "exit", 4)) == 0) {
            std::cout << "client uid:" << cli->uid << " has left...\n";
            break;
        }

        std::cout << "from client uid:" << cli->uid << ", msg: " << buff << '\n';

        bzero(buff, sizeof(buff));
    }
}

void printip(const in_addr addr) {
    printf("%d.%d.%d.%d",
        addr.s_addr & 0xff,
        (addr.s_addr & 0xff00) >> 8,
        (addr.s_addr & 0xff0000) >> 16,
        (addr.s_addr & 0xff000000) >> 24
    );
}

void Server::run(const int port) {
    // create socket
    const int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd == -1) {
        std::cout << "[Error] failed to created socket\n";
        return;
    }

    sockaddr_in server_addr{}, cli{};
    bzero(&server_addr,sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(port);

    if (bind(fd, reinterpret_cast<sockaddr *>(&server_addr), sizeof(server_addr)) != 0) {
        std::cout << "[Error] failed to bind to socket\n";
        return;
    }
    std::cout << "successfully bound to socket\n";

    if (listen(fd, 5) != 0) {
        std::cout << "[Error] failed to listen on socket:" << fd << '\n';
        return;
    }
    std::cout << "now listening on port:" << port <<'\n';

    while (true) {
        socklen_t cli_size = sizeof(sockaddr_in);
        const int connfd = accept(fd, reinterpret_cast<sockaddr *>(&cli), &cli_size);
        if (connfd < 0) {
            std::cout << "[Error] failed to accept connection\n";
            continue;
        }

        if ((global::cli_count + 1) == 5) {
            std::cout << "max clients reached\n";
            std::cout << "rejected: ";
            printip(cli.sin_addr);
            std::cout << '\n';
            close(connfd);
            continue;
        }
        ++global::cli_count;
        std::cout << "connection accpeted: ";
        printip(cli.sin_addr);
        std::cout << '\n';

        std::shared_ptr client = std::make_unique<client_t>();

        client->addr = cli;
        client->connfd = connfd;
        client->uid = global::highest_uid++;
        std::thread t(chat, client);
        t.detach();
    }

    close(fd);
}

Server::~Server() {
    std::cout << "Shutting down Server" << std::endl;
}
