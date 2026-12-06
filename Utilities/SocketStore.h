//
// Created by Ivan Riumkin on 2026-12-04.
//

#ifndef UNHEARD_COMMS_SERVER_SOCKETSTORE_H
#define UNHEARD_COMMS_SERVER_SOCKETSTORE_H
#include <netdb.h>
#include <unordered_map>
#include <vector>

class SocketStore {
public:
    int AddNewSocket(const char *ip, int port, const addrinfo *info6, const sockaddr *client_addr,
                     socklen_t client_addr_size);

    void RemoveSocket(const std::string &ip);

    [[nodiscard]] bool IsActiveSocket(const sockaddr_storage &storage) const;

    const std::unordered_map<std::string, std::vector<int> > &GetActiveSockets();

private:
    std::unordered_map<std::string, std::vector<int> > activeSockets{};
    static constexpr int reuse_port_option_value = 1;
};


#endif //UNHEARD_COMMS_SERVER_SOCKETSTORE_H
