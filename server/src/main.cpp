#include "networking/Server.h"

int main() {
    Server server{};
    server.run(27015);

    return 0;
}
