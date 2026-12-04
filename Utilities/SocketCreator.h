//
// Created by Ivan Riumkin on 2026-12-04.
//

#ifndef UNHEARD_COMMS_SERVER_SOCKETCREATOR_H
#define UNHEARD_COMMS_SERVER_SOCKETCREATOR_H
#include <netdb.h>
#include <unordered_map>
#include <vector>

// Must be a singleton
// TODO socket removal logic
class SocketCreator {
public:
    void AddNewSocket(const sockaddr_storage &storage, const char *ip, const int port) {
        const auto key = std::string(ip);
        if (!activeSockets.contains(key)) {
            auto new_socket = socket(storage.ss_family, SOCK_DGRAM, 0);

            if (new_socket == -1) {
                perror("SocketCreationError: ");
                throw std::runtime_error("Socket creation error");
            }

            std::vector value = {new_socket, port};
            activeSockets.emplace(key, value);
        }
    }

private:
    std::unordered_map<std::string, std::vector<int> > activeSockets{};
};


#endif //UNHEARD_COMMS_SERVER_SOCKETCREATOR_H
