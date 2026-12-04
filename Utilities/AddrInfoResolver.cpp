//
// Created by Ivan Riumkin on 2026-12-04.
//

#include "AddrInfoResolver.h"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <cstring>
#include <cstdio>

AddrInfoResolver::AddrInfoResolver() {
    std::memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET6;
    hints.ai_socktype = SOCK_DGRAM;
    hints.ai_flags = AI_PASSIVE;
}

AddrInfoResolver::~AddrInfoResolver() {
    Clear();
}

addrinfo *AddrInfoResolver::GetIPv6AddrInfo(const char *node, const char *port) {
    Resolve(node, port);

    for (auto p = serverInfo; p != nullptr; p = p->ai_next) {
        if (p->ai_family == AF_INET6) {
            const auto *ipv6 = reinterpret_cast<sockaddr_in6 *>(p->ai_addr);
            const void *addr = &(ipv6->sin6_addr);
            inet_ntop(p->ai_family, addr, iPString, sizeof iPString);
            printf(" Resolved for IpV6:  %s\n", iPString);
            return p;
        }
    }

    throw std::runtime_error("Ipv6 info not found");
}

void AddrInfoResolver::Resolve(const char *node, const char *port) {
    printf("Resolving addrinfo for: %s ... \n", node);
    int status = getaddrinfo(node, port, &hints, &serverInfo);
    printf("Resolved with status: %i \n", status);

    if (status != 0) {
        throw std::runtime_error("getaddrinfo error");
    }
}

void AddrInfoResolver::Clear() {
    if (serverInfo != nullptr) {
        freeaddrinfo(serverInfo);
    }
    serverInfo = nullptr;
}
