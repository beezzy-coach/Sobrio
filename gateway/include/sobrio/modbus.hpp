#pragma once
// Modbus TCP : encodage et décodage des trames, sans réseau (testable seul).
// Référence : « MODBUS Application Protocol Specification V1.1b3 » et « MODBUS Messaging on TCP/IP ».

#include <cstdint>
#include <stdexcept>
#include <vector>

namespace sobrio::modbus {

constexpr uint8_t kReadHoldingRegisters = 0x03;
constexpr std::size_t kMbapHeaderSize = 7;  // transaction (2) + protocole (2) + longueur (2) + unité (1)
constexpr uint16_t kMaxRegistersPerRead = 125;

/// Réponse d'exception renvoyée par l'équipement (ex. adresse de registre invalide).
class ModbusException : public std::runtime_error {
public:
    ModbusException(uint8_t function, uint8_t code);
    uint8_t function() const { return function_; }
    uint8_t code() const { return code_; }

private:
    uint8_t function_;
    uint8_t code_;
};

/// Requête « Read Holding Registers » (code fonction 0x03).
std::vector<uint8_t> encodeReadHoldingRequest(uint16_t transactionId, uint8_t unitId, uint16_t address,
                                              uint16_t count);

/// Longueur totale de la trame annoncée par l'en-tête MBAP (en-tête compris). Nécessite au moins 6 octets.
std::size_t frameLength(const std::vector<uint8_t>& header);

/// Décode la réponse à une lecture de registres ; lève ModbusException si l'équipement renvoie une exception.
std::vector<uint16_t> decodeReadHoldingResponse(const std::vector<uint8_t>& frame, uint16_t expectedTransactionId);

/// Côté serveur (compteur simulé) : décodage d'une requête de lecture.
struct ReadRequest {
    uint16_t transactionId;
    uint8_t unitId;
    uint8_t function;
    uint16_t address;
    uint16_t count;
};
ReadRequest decodeReadHoldingRequest(const std::vector<uint8_t>& frame);

/// Côté serveur : réponse normale (valeurs des registres) ou réponse d'exception.
std::vector<uint8_t> encodeReadHoldingResponse(const ReadRequest& request, const std::vector<uint16_t>& values);
std::vector<uint8_t> encodeExceptionResponse(const ReadRequest& request, uint8_t exceptionCode);

}  // namespace sobrio::modbus
