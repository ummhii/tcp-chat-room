#ifndef SERVER_H
#define SERVER_H

#include <queue>
#include <string>
#include <netinet/in.h>
#include <memory>
#include <atomic>

namespace global {
    inline std::atomic_int highest_uid(0);
    inline std::atomic_int cli_count(0);
}

struct client_t {
    sockaddr_in addr;
    int connfd;
    int uid;
    std::string name;
};

class Server {
    std::queue<client_t*> client_queue;
public:
    ~Server();

    static void run(int port);
private:
    static void chat(const std::shared_ptr<client_t>& cli);
};



#endif //SERVER_H
