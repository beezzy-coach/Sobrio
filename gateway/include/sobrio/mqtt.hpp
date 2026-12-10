#pragma once
// MQTT 3.1.1 minimal : connexion et publication en QoS 0, sans réseau (testable seul).
// Référence : OASIS « MQTT Version 3.1.1 », chapitres 2 et 3.

#include <cstdint>
#include <string>
#include <vector>

namespace sobrio::mqtt {

/// Encodage de la « longueur restante » : 1 à 4 octets, 7 bits par octet.
std::vector<uint8_t> encodeRemainingLength(std::size_t length);

/// Paquet CONNECT (session propre, sans identifiants).
std::vector<uint8_t> encodeConnect(const std::string& clientId, uint16_t keepAliveSeconds);

/// Vérifie un CONNACK (4 octets) ; renvoie le code de retour (0 = connexion acceptée).
uint8_t decodeConnack(const std::vector<uint8_t>& packet);

/// Paquet PUBLISH en QoS 0.
std::vector<uint8_t> encodePublish(const std::string& topic, const std::string& payload);

std::vector<uint8_t> encodePingReq();
std::vector<uint8_t> encodeDisconnect();

}  // namespace sobrio::mqtt
