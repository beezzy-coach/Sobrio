#pragma once
// Configuration de la passerelle : variables d'environnement + table des registres.

#include <cstdint>
#include <istream>
#include <string>
#include <vector>

namespace sobrio {

/// Un registre Modbus lu sur le compteur, et la machine Sobrio à laquelle il correspond.
struct RegisterMapping {
    uint16_t address;     // adresse du registre « holding » (base 0)
    std::string workshop; // code atelier, ex. USI
    std::string machine;  // code machine, ex. CMP-01 (doit exister dans Sobrio)
    double scale;         // valeur brute × scale = puissance en kW
};

struct GatewayConfig {
    std::string modbusHost = "localhost";
    uint16_t modbusPort = 5020;
    uint8_t modbusUnitId = 1;
    std::string mqttHost = "localhost";
    uint16_t mqttPort = 1883;
    std::string topicPrefix = "sobrio";
    int pollSeconds = 5;
    std::string registersFile = "registres.conf";
    std::vector<RegisterMapping> registers;
};

/// Lit la table des registres : une ligne par registre, « adresse atelier machine facteur ».
/// Les lignes vides et celles qui commencent par # sont ignorées.
std::vector<RegisterMapping> parseRegisters(std::istream& in);

/// Configuration lue dans les variables d'environnement (MODBUS_HOST, MQTT_HOST, POLL_SECONDS…).
GatewayConfig loadConfigFromEnv();

}  // namespace sobrio
