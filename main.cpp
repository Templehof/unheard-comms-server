#include <iostream>
#include <arpa/inet.h>

#include "Utilities/AddrInfoResolver.h"
#include "Utilities/Dispatchers.h"
#include "Utilities/SocketStore.h"

int main() {
    auto resolver = AddrInfoResolver();
    auto socket_store = SocketStore();

    std::vector<std::byte> storage(1024, std::byte{0});

    void *buf = storage.data();

    constexpr int reuse_port_option_value = 1;


    try {
        // Setup the addrinfo struct with the server information
        const auto *info6 = resolver.GetIPv6AddrInfo(nullptr, "1499");

        printf("Creating socket ... \n");

        // Create the socket, initially empty.
        const int initial_connection_socket_fd = socket(info6->ai_family, info6->ai_socktype, info6->ai_protocol);

        printf("Initial connection socket created ... \n");


        // Set the options needed to assign the future sockets to the same port
        setsockopt(initial_connection_socket_fd, SOL_SOCKET, SO_REUSEPORT, &reuse_port_option_value,
                   sizeof(reuse_port_option_value));

        setsockopt(initial_connection_socket_fd, SOL_SOCKET, SO_REUSEADDR, &reuse_port_option_value,
                   sizeof(reuse_port_option_value));


        printf("Socket options set ... \n");

        if (initial_connection_socket_fd == -1) {
            perror("socket() failed");
            throw std::runtime_error("socket() failed");
        }

        printf("binding socket ... \n");

        // Bind the socket to the local port (aka assigning a name to a socket)
        const int bind_result = bind(initial_connection_socket_fd, info6->ai_addr, info6->ai_addrlen);

        if (bind_result == -1) {
            perror("BindErr: ");
            throw std::runtime_error("bind() failed");
        }

        printf("Starting the receiver loop ... \n");

        while (true) {
            // Since the socket is of the UDP type we so not need to call listen() and accept.
            // Instead we will receive bytes on this socket and manage individual client socket creation manually.

            dispatcher::ProcessConnectionRequest(initial_connection_socket_fd, buf, socket_store, info6);
        }
    } catch (std::exception &e) {
        std::cerr << e.what() << std::endl;
    }


    printf("Exiting ...");
    return 0;
}
