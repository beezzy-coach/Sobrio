#pragma once
// Petite surcouche des sockets POSIX (Linux, macOS, WSL).

#include <cstdint>
#include <string>
#include <vector>

namespace sobrio::tcp {

/// Connexion TCP cliente ; la socket est fermée à la destruction.
class Connection {
public:
    Connection(const std::string& host, uint16_t port, int timeoutSeconds = 5);
    explicit Connection(int fd) : fd_(fd) {}
    ~Connection();
    Connection(const Connection&) = delete;
    Connection& operator=(const Connection&) = delete;

    void sendAll(const std::vector<uint8_t>& data);
    /// Lit exactement n octets (lève une exception si la connexion est coupée ou si le délai expire).
    std::vector<uint8_t> receiveExactly(std::size_t n);

private:
    int fd_ = -1;
};

/// Socket d'écoute (côté serveur, pour le compteur simulé).
class Listener {
public:
    explicit Listener(uint16_t port);
    ~Listener();
    Listener(const Listener&) = delete;
    Listener& operator=(const Listener&) = delete;

    /// Attend un client et renvoie le descripteur de la connexion acceptée.
    int accept();

private:
    int fd_ = -1;
};

}  // namespace sobrio::tcp
