#include "networking/Client.h"

int main() {
    Client client{};

    client.run("127.0.0.1", 27015);

    return 0;
}
