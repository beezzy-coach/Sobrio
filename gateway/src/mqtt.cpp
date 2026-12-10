#include "sobrio/mqtt.hpp"

#include <stdexcept>

namespace sobrio::mqtt {

namespace {

void putString(std::vector<uint8_t>& out, const std::string& s) {
    if (s.size() > 0xFFFF) {
        throw std::invalid_argument("chaîne MQTT trop longue");
    }
    out.push_back(static_cast<uint8_t>(s.size() >> 8));
    out.push_back(static_cast<uint8_t>(s.size() & 0xFF));
    out.insert(out.end(), s.begin(), s.end());
}

std::vector<uint8_t> withFixedHeader(uint8_t type, const std::vector<uint8_t>& body) {
    std::vector<uint8_t> out{type};
    auto len = encodeRemainingLength(body.size());
    out.insert(out.end(), len.begin(), len.end());
    out.insert(out.end(), body.begin(), body.end());
    return out;
}

}  // namespace

std::vector<uint8_t> encodeRemainingLength(std::size_t length) {
    if (length > 268'435'455) {
        throw std::invalid_argument("paquet MQTT trop grand");
    }
    std::vector<uint8_t> out;
    do {
        uint8_t byte = length % 128;
        length /= 128;
        if (length > 0) {
            byte |= 0x80;
        }
        out.push_back(byte);
    } while (length > 0);
    return out;
}

std::vector<uint8_t> encodeConnect(const std::string& clientId, uint16_t keepAliveSeconds) {
    std::vector<uint8_t> body;
    putString(body, "MQTT");
    body.push_back(4);     // niveau de protocole : 3.1.1
    body.push_back(0x02);  // drapeaux : session propre
    // TODO: À implémenter par le développeur (SOB-034) — nom d'utilisateur et mot de passe (drapeaux 0x80 et 0x40)
    body.push_back(static_cast<uint8_t>(keepAliveSeconds >> 8));
    body.push_back(static_cast<uint8_t>(keepAliveSeconds & 0xFF));
    putString(body, clientId);
    return withFixedHeader(0x10, body);
}

uint8_t decodeConnack(const std::vector<uint8_t>& packet) {
    if (packet.size() != 4 || packet[0] != 0x20 || packet[1] != 0x02) {
        throw std::runtime_error("CONNACK invalide");
    }
    return packet[3];
}

std::vector<uint8_t> encodePublish(const std::string& topic, const std::string& payload) {
    std::vector<uint8_t> body;
    putString(body, topic);
    body.insert(body.end(), payload.begin(), payload.end());  // QoS 0 : pas d'identifiant de paquet
    return withFixedHeader(0x30, body);
}

std::vector<uint8_t> encodePingReq() {
    return {0xC0, 0x00};
}

std::vector<uint8_t> encodeDisconnect() {
    return {0xE0, 0x00};
}

}  // namespace sobrio::mqtt
