// Passerelle Sobrio : lit les compteurs électriques en Modbus TCP et publie la puissance de chaque machine
// sur le broker MQTT, dans le même format que le simulateur d'usine.
//
//   MODBUS_HOST=localhost MQTT_HOST=localhost REGISTERS_FILE=registres.conf ./build/sobrio-gateway
//
// Voir le wiki, page « Passerelle et capteur (C/C++) ».

#include <atomic>
#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>

#include "sobrio/config.hpp"
#include "sobrio/modbus.hpp"
#include "sobrio/mqtt.hpp"
#include "sobrio/payload.hpp"
#include "sobrio/tcp.hpp"

namespace {

std::atomic<bool> running{true};

void onSignal(int) {
    running = false;
}

/// Lit un registre « holding » ; une requête par registre pour l'instant.
uint16_t readRegister(sobrio::tcp::Connection& modbus, uint16_t& transactionId, uint8_t unitId, uint16_t address) {
    // TODO: À implémenter par le développeur (SOB-058) — regrouper les adresses contiguës en une seule requête
    const uint16_t tid = ++transactionId;
    modbus.sendAll(sobrio::modbus::encodeReadHoldingRequest(tid, unitId, address, 1));
    auto frame = modbus.receiveExactly(6);
    auto rest = modbus.receiveExactly(sobrio::modbus::frameLength(frame) - 6);
    frame.insert(frame.end(), rest.begin(), rest.end());
    // TODO: À implémenter par le développeur (SOB-059) — valeurs 32 bits (deux registres, flottant IEEE 754)
    return sobrio::modbus::decodeReadHoldingResponse(frame, tid).at(0);
}

}  // namespace

int main() {
    std::signal(SIGINT, onSignal);
    std::signal(SIGTERM, onSignal);

    // TODO: À implémenter par le développeur (SOB-056) — journal avec niveaux (INFO, WARN, ERROR) et horodatage
    try {
        const sobrio::GatewayConfig config = sobrio::loadConfigFromEnv();
        std::cout << "Passerelle : " << config.registers.size() << " registre(s) lus sur " << config.modbusHost << ":"
                  << config.modbusPort << " toutes les " << config.pollSeconds << " s" << std::endl;

        // TODO: À implémenter par le développeur (SOB-057) — reconnexion automatique (Modbus et MQTT) avec
        // attente croissante, au lieu de s'arrêter à la première coupure.
        sobrio::tcp::Connection mqtt(config.mqttHost, config.mqttPort);
        mqtt.sendAll(sobrio::mqtt::encodeConnect("sobrio-gateway", 60));
        if (sobrio::mqtt::decodeConnack(mqtt.receiveExactly(4)) != 0) {
            throw std::runtime_error("connexion MQTT refusée");
        }
        sobrio::tcp::Connection modbus(config.modbusHost, config.modbusPort);
        // TODO: À implémenter par le développeur (SOB-060) — compteurs en Modbus RTU (liaison série RS-485)

        uint16_t transactionId = 0;
        while (running) {
            const auto now = std::chrono::system_clock::now();
            for (const auto& r : config.registers) {
                const double kw = readRegister(modbus, transactionId, config.modbusUnitId, r.address) * r.scale;
                mqtt.sendAll(sobrio::mqtt::encodePublish(sobrio::topicFor(config.topicPrefix, r.workshop, r.machine),
                                                         sobrio::powerMessage(now, kw)));
            }
            // TODO: À implémenter par le développeur (SOB-037) — tampon sur disque quand le broker est injoignable
            for (int i = 0; i < config.pollSeconds * 10 && running; ++i) {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
        }
        mqtt.sendAll(sobrio::mqtt::encodeDisconnect());
        std::cout << "Passerelle arrêtée proprement" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << std::endl;
        return 1;
    }
}
