// Compteur électrique simulé : un serveur Modbus TCP qui expose la puissance de trois machines,
// comme un vrai compteur multi-voies installé dans l'armoire électrique de l'atelier.
//
//   ./build/compteur-simule            # écoute sur le port 5020 (METER_PORT pour le changer)
//
// Registres « holding » (puissance en dixièmes de kW, entier non signé 16 bits) :
//   0 → compresseur CMP-01 · 1 → centrale de traitement d'air CTA-01 · 2 → éclairage ECL-01

#include <chrono>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <random>
#include <string>

#include "sobrio/modbus.hpp"
#include "sobrio/tcp.hpp"

namespace {

constexpr uint8_t kIllegalFunction = 0x01;
constexpr uint8_t kIllegalDataAddress = 0x02;

struct Channel {
    const char* machine;
    double nominalKw;
    double workingRatio;  // part de la puissance nominale pendant les heures d'ouverture
    double closedRatio;   // … et en dehors (fuites, veilles : le gaspillage que Sobrio doit repérer)
};

constexpr Channel kChannels[] = {
    {"CMP-01", 37.0, 0.75, 0.22},
    {"CTA-01", 18.0, 0.60, 0.25},
    {"ECL-01", 6.0, 1.00, 0.10},
};
constexpr std::size_t kChannelCount = sizeof kChannels / sizeof kChannels[0];

/// Atelier ouvert du lundi au vendredi, de 6 h à 21 h (heure locale : variable TZ, ex. Europe/Paris).
bool workshopOpen(std::time_t now) {
    std::tm local{};
    localtime_r(&now, &local);
    const bool weekday = local.tm_wday >= 1 && local.tm_wday <= 5;
    return weekday && local.tm_hour >= 6 && local.tm_hour < 21;
}

uint16_t registerValue(const Channel& c, bool open, std::mt19937& rng) {
    std::uniform_real_distribution<double> noise(-0.05, 0.05);
    const double kw = c.nominalKw * (open ? c.workingRatio : c.closedRatio) * (1 + noise(rng));
    return static_cast<uint16_t>(std::lround(std::fmax(0.0, kw) * 10));
}

void serve(int fd, std::mt19937& rng) {
    sobrio::tcp::Connection client(fd);
    while (true) {
        auto frame = client.receiveExactly(6);
        auto rest = client.receiveExactly(sobrio::modbus::frameLength(frame) - 6);
        frame.insert(frame.end(), rest.begin(), rest.end());
        const auto req = sobrio::modbus::decodeReadHoldingRequest(frame);
        if (req.function != sobrio::modbus::kReadHoldingRegisters) {
            client.sendAll(sobrio::modbus::encodeExceptionResponse(req, kIllegalFunction));
            continue;
        }
        if (req.count == 0 || req.address + req.count > kChannelCount) {
            client.sendAll(sobrio::modbus::encodeExceptionResponse(req, kIllegalDataAddress));
            continue;
        }
        const bool open = workshopOpen(std::time(nullptr));
        std::vector<uint16_t> values;
        for (uint16_t i = 0; i < req.count; ++i) {
            values.push_back(registerValue(kChannels[req.address + i], open, rng));
        }
        client.sendAll(sobrio::modbus::encodeReadHoldingResponse(req, values));
    }
}

}  // namespace

int main() {
    const char* portEnv = std::getenv("METER_PORT");
    const uint16_t port = static_cast<uint16_t>(portEnv ? std::stoi(portEnv) : 5020);
    std::mt19937 rng(7);  // graine fixe : toute l'équipe voit les mêmes valeurs
    try {
        sobrio::tcp::Listener listener(port);
        std::cout << "Compteur simulé : Modbus TCP sur le port " << port << ", " << kChannelCount << " voies"
                  << std::endl;
        while (true) {
            const int fd = listener.accept();
            try {
                serve(fd, rng);
            } catch (const std::exception& e) {
                std::cout << "Client déconnecté (" << e.what() << ")" << std::endl;
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << std::endl;
        return 1;
    }
}
