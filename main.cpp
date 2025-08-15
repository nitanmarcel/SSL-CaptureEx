#include <iostream>
#include "sslhook.hpp"
#include "client.hpp"

int main() {
    install_hook_SSL_read();
    install_hook_SSL_write();

    make_request();

    return 0;
}