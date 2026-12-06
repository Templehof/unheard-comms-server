//
// Created by Ivan Riumkin on 2026-12-05.
//

#ifndef UNHEARD_COMMS_SERVER_DISPATCHERS_H
#define UNHEARD_COMMS_SERVER_DISPATCHERS_H
#include <ranges>
#include <unordered_map>
#include <vector>
#include <arpa/inet.h>

#include "SocketStore.h"

namespace dispatcher {
    inline void SendConnectionAck(int socket_fd) {
        send(socket_fd, "Connection Acknowledged!", strlen("Connection Acknowledged!"), 0);
    }

    inline void ProcessConnectionRequest(const int initial_connection_socket_fd, void *buffer, SocketStore &store,
                                         const addrinfo *info6) {
        sockaddr client_addr{};
        socklen_t addr_size = sizeof(client_addr);

        // We need to capture the address information thus we setup the needed placeholders above and pass them.
        const ssize_t numbytes = recvfrom(initial_connection_socket_fd, buffer, 1024l - 1, 0, &client_addr, &addr_size);

        if (numbytes == -1) {
            perror("recvfrom() failed");
            throw std::runtime_error("recvfrom() failed");
        }

        auto *addr_in6 = reinterpret_cast<sockaddr_in6 *>(&client_addr);

        char ip_str[INET6_ADDRSTRLEN];
        inet_ntop(AF_INET6, &addr_in6->sin6_addr, ip_str, INET6_ADDRSTRLEN);
        const uint16_t port = ntohs(addr_in6->sin6_port);

        const int socket_fd = store.AddNewSocket(ip_str, port, info6, &client_addr, addr_size);

        printf("Received and processed connect request ... %i \n", socket_fd);
        SendConnectionAck(socket_fd);
    }

    inline void SendBroadcast(std::unordered_map<std::string, std::vector<int> > &activeSockets, char msg[]) {
        for (auto &val: activeSockets | std::views::values) {
            const int socket_fd = val[0];
            send(socket_fd, msg, strlen(msg), 0);
        }
    }
}

#endif //UNHEARD_COMMS_SERVER_DISPATCHERS_H
