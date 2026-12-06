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
    const auto *sock_addr_v6 = reinterpret_cast<sockaddr_in6 *>(serverInfo->ai_addr);
    inet_ntop(serverInfo->ai_family, &sock_addr_v6->sin6_addr, iPString, sizeof iPString);
    printf(" Resolved for IpV6:  %s\n", iPString);
    return serverInfo;
}

void AddrInfoResolver::Resolve(const char *node, const char *port) {
    int status = getaddrinfo(node, port, &hints, &serverInfo);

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
