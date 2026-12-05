#include <iostream>
#include <arpa/inet.h>

#include "Utilities/AddrInfoResolver.h"
#include "Utilities/Dispatchers.h"
#include "Utilities/SocketStore.h"

int main() {
    sockaddr_storage client_addr{};
    socklen_t addr_size = sizeof(client_addr);
    auto resolver = AddrInfoResolver();
    auto socket_store = SocketStore();

    std::vector<std::byte> storage(1024, std::byte{0});

    void *buf = storage.data();

    constexpr int reuse_port_option_value = 1;


    try {
        const auto *info6 = resolver.GetIPv6AddrInfo(nullptr, "1499");

        printf("Creating socket ... \n");

        const int initial_connection_socket_fd = socket(info6->ai_family, info6->ai_socktype, info6->ai_protocol);

        printf("Initial connection socket created ... \n");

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

        const int bind_result = bind(initial_connection_socket_fd, info6->ai_addr, info6->ai_addrlen);

        if (bind_result == -1) {
            perror("BindErr: ");
            throw std::runtime_error("bind() failed");
        }

        printf("Starting the receiver loop ... \n");

        while (true) {
            dispatcher::ProcessConnectionRequest(initial_connection_socket_fd, buf, client_addr, addr_size, socket_store, info6);

            // const ssize_t numbytes = recvfrom(initial_connection_socket_fd, buf, 1024l - 1, 0,
            //                                   reinterpret_cast<sockaddr *>(&client_addr), &addr_size);
            //
            // if (numbytes == -1) {
            //     perror("recvfrom() failed");
            //     throw std::runtime_error("recvfrom() failed");
            // }
            //
            // auto *addr_in6 = reinterpret_cast<sockaddr_in6 *>(&client_addr);
            //
            // char ip_str[INET6_ADDRSTRLEN];
            // inet_ntop(AF_INET6, &addr_in6->sin6_addr, ip_str, INET6_ADDRSTRLEN);
            // const uint16_t port = ntohs(addr_in6->sin6_port);
            //
            // printf("Received connection from %s:%hu ... \n", ip_str, port);
        }

    } catch (std::exception &e) {
        std::cerr << e.what() << std::endl;
    }


    printf("Exiting ...");
    return 0;
}
