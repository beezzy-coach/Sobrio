#include "sobrio/tcp.hpp"

#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <stdexcept>

namespace sobrio::tcp {

namespace {

[[noreturn]] void fail(const std::string& what) {
    throw std::runtime_error(what + " : " + std::strerror(errno));
}

}  // namespace

Connection::Connection(const std::string& host, uint16_t port, int timeoutSeconds) {
    addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    addrinfo* res = nullptr;
    const std::string service = std::to_string(port);
    if (getaddrinfo(host.c_str(), service.c_str(), &hints, &res) != 0 || res == nullptr) {
        throw std::runtime_error("hôte introuvable : " + host);
    }
    for (addrinfo* ai = res; ai != nullptr; ai = ai->ai_next) {
        fd_ = ::socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
        if (fd_ < 0) {
            continue;
        }
        if (::connect(fd_, ai->ai_addr, ai->ai_addrlen) == 0) {
            break;
        }
        ::close(fd_);
        fd_ = -1;
    }
    freeaddrinfo(res);
    if (fd_ < 0) {
        fail("connexion impossible à " + host + ":" + service);
    }
    timeval tv{timeoutSeconds, 0};
    setsockopt(fd_, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);
    setsockopt(fd_, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof tv);
}

Connection::~Connection() {
    if (fd_ >= 0) {
        ::close(fd_);
    }
}

void Connection::sendAll(const std::vector<uint8_t>& data) {
    std::size_t sent = 0;
    while (sent < data.size()) {
        const ssize_t n = ::send(fd_, data.data() + sent, data.size() - sent, MSG_NOSIGNAL);
        if (n <= 0) {
            fail("envoi TCP");
        }
        sent += static_cast<std::size_t>(n);
    }
}

std::vector<uint8_t> Connection::receiveExactly(std::size_t n) {
    std::vector<uint8_t> buf(n);
    std::size_t got = 0;
    while (got < n) {
        const ssize_t r = ::recv(fd_, buf.data() + got, n - got, 0);
        if (r == 0) {
            throw std::runtime_error("connexion fermée par l'équipement");
        }
        if (r < 0) {
            fail("réception TCP");
        }
        got += static_cast<std::size_t>(r);
    }
    return buf;
}

Listener::Listener(uint16_t port) {
    fd_ = ::socket(AF_INET, SOCK_STREAM, 0);
    if (fd_ < 0) {
        fail("socket");
    }
    int yes = 1;
    setsockopt(fd_, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(port);
    if (::bind(fd_, reinterpret_cast<sockaddr*>(&addr), sizeof addr) < 0) {
        fail("bind sur le port " + std::to_string(port));
    }
    if (::listen(fd_, 8) < 0) {
        fail("listen");
    }
}

Listener::~Listener() {
    if (fd_ >= 0) {
        ::close(fd_);
    }
}

int Listener::accept() {
    const int client = ::accept(fd_, nullptr, nullptr);
    if (client < 0) {
        fail("accept");
    }
    return client;
}

}  // namespace sobrio::tcp
