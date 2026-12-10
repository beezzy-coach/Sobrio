#include "sobrio/config.hpp"

#include <cstdlib>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace sobrio {

namespace {

std::string env(const char* name, const std::string& fallback) {
    const char* value = std::getenv(name);
    return (value != nullptr && *value != '\0') ? value : fallback;
}

}  // namespace

std::vector<RegisterMapping> parseRegisters(std::istream& in) {
    std::vector<RegisterMapping> out;
    std::string line;
    int lineNo = 0;
    while (std::getline(in, line)) {
        ++lineNo;
        const auto start = line.find_first_not_of(" \t\r");
        if (start == std::string::npos || line[start] == '#') {
            continue;
        }
        std::istringstream fields(line);
        long address = -1;
        RegisterMapping m{};
        if (!(fields >> address >> m.workshop >> m.machine >> m.scale) || address < 0 || address > 0xFFFF) {
            // TODO: À implémenter par le développeur (SOB-061) — message d'erreur clair (colonne fautive, exemple)
            throw std::runtime_error("table des registres : ligne " + std::to_string(lineNo) + " invalide");
        }
        m.address = static_cast<uint16_t>(address);
        out.push_back(m);
    }
    return out;
}

GatewayConfig loadConfigFromEnv() {
    GatewayConfig c;
    c.modbusHost = env("MODBUS_HOST", c.modbusHost);
    c.modbusPort = static_cast<uint16_t>(std::stoi(env("MODBUS_PORT", std::to_string(c.modbusPort))));
    c.modbusUnitId = static_cast<uint8_t>(std::stoi(env("MODBUS_UNIT_ID", std::to_string(c.modbusUnitId))));
    c.mqttHost = env("MQTT_HOST", c.mqttHost);
    c.mqttPort = static_cast<uint16_t>(std::stoi(env("MQTT_PORT", std::to_string(c.mqttPort))));
    c.topicPrefix = env("MQTT_TOPIC_PREFIX", c.topicPrefix);
    c.pollSeconds = std::stoi(env("POLL_SECONDS", std::to_string(c.pollSeconds)));
    c.registersFile = env("REGISTERS_FILE", c.registersFile);
    std::ifstream file(c.registersFile);
    if (!file) {
        throw std::runtime_error("table des registres introuvable : " + c.registersFile);
    }
    c.registers = parseRegisters(file);
    return c;
}

}  // namespace sobrio
