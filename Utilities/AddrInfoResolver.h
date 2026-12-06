//
// Created by Ivan Riumkin on 2026-12-04.
//

#ifndef UNHEARD_COMMS_SERVER_ADDRINFORESOLVER_H
#define UNHEARD_COMMS_SERVER_ADDRINFORESOLVER_H
#include <netdb.h>


class AddrInfoResolver {
public:
    AddrInfoResolver();

    ~AddrInfoResolver();

    addrinfo *GetIPv6AddrInfo(const char *node, const char *port);

private:
    addrinfo hints{};
    addrinfo *serverInfo = nullptr;

    void Clear();
};

#endif //UNHEARD_COMMS_SERVER_ADDRINFORESOLVER_H
