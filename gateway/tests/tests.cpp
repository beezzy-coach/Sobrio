// Tests unitaires de la passerelle, sans réseau : ctest --test-dir build --output-on-failure
// Un test = une fonction ; CHECK s'arrête à la première erreur et affiche la ligne fautive.

#include <chrono>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "sobrio/config.hpp"
#include "sobrio/modbus.hpp"
#include "sobrio/mqtt.hpp"
#include "sobrio/payload.hpp"

#define CHECK(cond)                                                                       \
    do {                                                                                  \
        if (!(cond)) throw std::runtime_error(std::string("ligne ") + std::to_string(__LINE__) + " : " #cond); \
    } while (0)

using Bytes = std::vector<uint8_t>;

namespace {

void modbusRequestFrame() {
    // Exemple de la spécification : lire 1 registre à l'adresse 0, unité 1, transaction 1
    const Bytes expected{0x00, 0x01, 0x00, 0x00, 0x00, 0x06, 0x01, 0x03, 0x00, 0x00, 0x00, 0x01};
    CHECK(sobrio::modbus::encodeReadHoldingRequest(1, 1, 0, 1) == expected);
}

void modbusResponseRoundTrip() {
    const auto req = sobrio::modbus::decodeReadHoldingRequest(sobrio::modbus::encodeReadHoldingRequest(42, 1, 0, 3));
    CHECK(req.transactionId == 42 && req.address == 0 && req.count == 3);
    const auto frame = sobrio::modbus::encodeReadHoldingResponse(req, {278, 108, 60});
    CHECK(sobrio::modbus::frameLength(frame) == frame.size());
    CHECK((sobrio::modbus::decodeReadHoldingResponse(frame, 42) == std::vector<uint16_t>{278, 108, 60}));
}

void modbusExceptionIsReported() {
    const auto req = sobrio::modbus::decodeReadHoldingRequest(sobrio::modbus::encodeReadHoldingRequest(7, 1, 9, 1));
    const auto frame = sobrio::modbus::encodeExceptionResponse(req, 0x02);
    try {
        sobrio::modbus::decodeReadHoldingResponse(frame, 7);
        CHECK(false);
    } catch (const sobrio::modbus::ModbusException& e) {
        CHECK(e.code() == 0x02 && e.function() == 0x03);
    }
}

void modbusRejectsWrongTransaction() {
    const auto req = sobrio::modbus::decodeReadHoldingRequest(sobrio::modbus::encodeReadHoldingRequest(1, 1, 0, 1));
    bool thrown = false;
    try {
        sobrio::modbus::decodeReadHoldingResponse(sobrio::modbus::encodeReadHoldingResponse(req, {1}), 2);
    } catch (const std::runtime_error&) {
        thrown = true;
    }
    CHECK(thrown);
}

void mqttRemainingLength() {
    CHECK(sobrio::mqtt::encodeRemainingLength(0) == Bytes{0x00});
    CHECK(sobrio::mqtt::encodeRemainingLength(127) == Bytes{0x7F});
    CHECK((sobrio::mqtt::encodeRemainingLength(128) == Bytes{0x80, 0x01}));
    CHECK((sobrio::mqtt::encodeRemainingLength(16'383) == Bytes{0xFF, 0x7F}));
    CHECK((sobrio::mqtt::encodeRemainingLength(16'384) == Bytes{0x80, 0x80, 0x01}));
}

void mqttConnectPacket() {
    const auto p = sobrio::mqtt::encodeConnect("gw", 60);
    const Bytes expected{0x10, 14, 0x00, 0x04, 'M', 'Q', 'T', 'T', 0x04, 0x02, 0x00, 60, 0x00, 0x02, 'g', 'w'};
    CHECK(p == expected);
    CHECK((sobrio::mqtt::decodeConnack({0x20, 0x02, 0x00, 0x00}) == 0));
}

void mqttPublishPacket() {
    const auto p = sobrio::mqtt::encodePublish("a/b", "{}");
    const Bytes expected{0x30, 7, 0x00, 0x03, 'a', '/', 'b', '{', '}'};
    CHECK(p == expected);
}

void payloadFormat() {
    const auto t = std::chrono::system_clock::from_time_t(1'796'112'000);  // 2026-12-01T08:00:00Z
    CHECK(sobrio::isoUtc(t) == "2026-12-01T08:00:00Z");
    CHECK(sobrio::powerMessage(t, 12.5) == R"({"ts": "2026-12-01T08:00:00Z", "power_kw": 12.50})");
    CHECK(sobrio::powerMessage(t, -0.01) == R"({"ts": "2026-12-01T08:00:00Z", "power_kw": 0.00})");
    CHECK(sobrio::topicFor("sobrio", "USI", "CMP-01") == "sobrio/USI/CMP-01/power");
}

void registersTable() {
    std::istringstream in("# adresse atelier machine facteur\n\n0 USI CMP-01 0.1\n  2 USI ECL-01 0.1\n");
    const auto regs = sobrio::parseRegisters(in);
    CHECK(regs.size() == 2);
    CHECK(regs[1].address == 2 && regs[1].machine == "ECL-01" && regs[1].scale == 0.1);
    std::istringstream bad("0 USI\n");
    bool thrown = false;
    try {
        sobrio::parseRegisters(bad);
    } catch (const std::runtime_error&) {
        thrown = true;
    }
    CHECK(thrown);
}

}  // namespace

int main() {
    const std::pair<const char*, void (*)()> tests[] = {
        {"trame de requête Modbus", modbusRequestFrame},
        {"aller-retour réponse Modbus", modbusResponseRoundTrip},
        {"exception Modbus", modbusExceptionIsReported},
        {"transaction Modbus inattendue", modbusRejectsWrongTransaction},
        {"longueur restante MQTT", mqttRemainingLength},
        {"paquet CONNECT", mqttConnectPacket},
        {"paquet PUBLISH", mqttPublishPacket},
        {"format des messages", payloadFormat},
        {"table des registres", registersTable},
    };
    int failures = 0;
    for (const auto& [name, test] : tests) {
        try {
            test();
            std::cout << "ok   " << name << '\n';
        } catch (const std::exception& e) {
            ++failures;
            std::cout << "ÉCHEC " << name << " — " << e.what() << '\n';
        }
    }
    std::cout << (failures == 0 ? "Tous les tests passent" : "Des tests échouent") << std::endl;
    return failures == 0 ? 0 : 1;
}
