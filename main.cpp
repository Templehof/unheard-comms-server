#include <iostream>
#include <arpa/inet.h>

#include "Utilities/AddrInfoResolver.h"

int main() {
    sockaddr_storage client_addr{};
    socklen_t addr_size = sizeof(client_addr);
    AddrInfoResolver resolver = AddrInfoResolver();

    char buf[1024l];


    try {
        const auto *info6 = resolver.GetIPv6AddrInfo(nullptr, "1488");
        const int socket_fd = socket(info6->ai_family, info6->ai_socktype, info6->ai_protocol);

        if (socket_fd == -1) {
            throw std::runtime_error("socket() failed");
        }

        const int bind_result = bind(socket_fd, info6->ai_addr, info6->ai_addrlen);

        if (bind_result == -1) {
            perror("BindErr: ");
            throw std::runtime_error("bind() failed");
        }

        while (true) {
            const ssize_t numbytes = recvfrom(socket_fd, buf, 1024l - 1, 0, reinterpret_cast<sockaddr *>(&client_addr),
                                              &addr_size);

            if (numbytes == -1) {
                perror("recvfrom() failed");
                throw std::runtime_error("recvfrom() failed");
            }

            auto *addr_in6 = reinterpret_cast<sockaddr_in6 *>(&client_addr);
            char ip_str[INET6_ADDRSTRLEN];
            inet_ntop(AF_INET6, addr_in6, ip_str, INET6_ADDRSTRLEN);
            uint16_t port = ntohs(addr_in6->sin6_port);


        }
    } catch (std::exception &e) {
        std::cerr << e.what() << std::endl;
    }
    return 0;
}
