#include <iostream>

#include "Utilities/AddrInfoResolver.h"

int main() {
    sockaddr_storage their_adr{};
    socklen_t addr_size = sizeof(their_adr);
    AddrInfoResolver resolver = AddrInfoResolver();

    char buf[1024];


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
            int numbytes = recvfrom(socket_fd, buf, 1024 - 1, 0, reinterpret_cast<sockaddr *>(&their_adr), &addr_size);

            if (numbytes == -1) {
                perror("recvfrom() failed");
                throw std::runtime_error("recvfrom() failed");
            }

            printf("listener: packet is %d bytes long\n", numbytes);
            buf[numbytes] = '\0';

            printf("listener: packet contains \"%s\"\n", buf);
        }

    } catch (std::exception &e) {
        std::cerr << e.what() << std::endl;
    }
    return 0;
}
