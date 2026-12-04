//
// Created by Ivan Riumkin on 2026-12-04.
//

#ifndef UNHEARD_COMMS_SERVER_ADDRINFORESOLVER_H
#define UNHEARD_COMMS_SERVER_ADDRINFORESOLVER_H

#include <sys/socket.h>
#include <netdb.h>
#include <stdexcept>


class AddrInfoResolver {
public:
    AddrInfoResolver();

    ~AddrInfoResolver();

    addrinfo *GetIPv6AddrInfo(const char *node, const char *port);

private:
    char iPString[INET6_ADDRSTRLEN]{};
    addrinfo hints{};
    addrinfo *serverInfo = nullptr;

    void Resolve(const char *node, const char *port);

    void Clear();
};

#endif //UNHEARD_COMMS_SERVER_ADDRINFORESOLVER_H
