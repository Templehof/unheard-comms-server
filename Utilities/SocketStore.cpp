//
// Created by Ivan Riumkin on 2026-12-04.
//

#include "SocketStore.h"
#include <unistd.h>

int SocketStore::AddNewSocket(const char *ip, const int port, const addrinfo *info6, const sockaddr *client_addr,
                              const socklen_t client_addr_size) {
    const auto key = std::string(ip);

    if (!activeSockets.contains(key)) {
        const auto new_socket_fd = socket(info6->ai_family, info6->ai_socktype, info6->ai_protocol);

        if (new_socket_fd == -1) {
            perror("SocketCreationError: ");
            throw std::runtime_error("Socket creation error");
        }

        setsockopt(new_socket_fd, SOL_SOCKET, SO_REUSEPORT, &reuse_port_option_value, sizeof(reuse_port_option_value));
        setsockopt(new_socket_fd, SOL_SOCKET, SO_REUSEADDR, &reuse_port_option_value, sizeof(reuse_port_option_value));

        // bind the new socket (aka assign a name to the new socket)
        const int bind_result = bind(new_socket_fd, info6->ai_addr, info6->ai_addrlen);

        if (bind_result == -1) {
            perror("NewSocketBindError: ");
            throw std::runtime_error("NewSocket Bind error");
        }

        // Now, the new socket is prepared with the all the new address information.
        // Since this is udp connection, the call just saves the addr information without initiating the handshake.
        const int connect_result = connect(new_socket_fd, client_addr, client_addr_size);

        if (connect_result == -1) {
            perror("NewSocketConnectError: ");
            throw std::runtime_error("NewSocket connect error");
        }

        std::vector value = {new_socket_fd, port};
        activeSockets.emplace(key, value);
        return new_socket_fd;
    }

    return activeSockets[key][0];
}

void SocketStore::RemoveSocket(const std::string &ip) {
    const auto key = std::string(ip);
    if (!activeSockets.contains(key)) {
        return;
    }
    close(activeSockets[key][0]);
    activeSockets.erase(key);
}

bool SocketStore::IsActiveSocket(const sockaddr_storage &storage) const {
    const auto key = std::string(storage.ss_family, SOCK_DGRAM);
    return activeSockets.contains(key);
}

const std::unordered_map<std::string, std::vector<int> > &SocketStore::GetActiveSockets() {
    return activeSockets;
}
