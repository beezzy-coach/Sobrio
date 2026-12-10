#include "sobrio/modbus.hpp"

#include <string>

namespace sobrio::modbus {

namespace {

void put16(std::vector<uint8_t>& out, uint16_t value) {
    out.push_back(static_cast<uint8_t>(value >> 8));  // Modbus est « big-endian »
    out.push_back(static_cast<uint8_t>(value & 0xFF));
}

uint16_t get16(const std::vector<uint8_t>& in, std::size_t pos) {
    return static_cast<uint16_t>((in.at(pos) << 8) | in.at(pos + 1));
}

std::vector<uint8_t> mbap(uint16_t transactionId, uint8_t unitId, uint16_t pduLength) {
    std::vector<uint8_t> out;
    put16(out, transactionId);
    put16(out, 0);              // identifiant de protocole : toujours 0 pour Modbus
    put16(out, pduLength + 1);  // longueur : unité + PDU
    out.push_back(unitId);
    return out;
}

}  // namespace

ModbusException::ModbusException(uint8_t function, uint8_t code)
    : std::runtime_error("exception Modbus " + std::to_string(code) + " sur la fonction " + std::to_string(function)),
      function_(function),
      code_(code) {}

std::vector<uint8_t> encodeReadHoldingRequest(uint16_t transactionId, uint8_t unitId, uint16_t address,
                                              uint16_t count) {
    if (count == 0 || count > kMaxRegistersPerRead) {
        throw std::invalid_argument("nombre de registres hors limites (1 à 125)");
    }
    auto out = mbap(transactionId, unitId, 5);
    out.push_back(kReadHoldingRegisters);
    put16(out, address);
    put16(out, count);
    return out;
}

std::size_t frameLength(const std::vector<uint8_t>& header) {
    return 6 + get16(header, 4);
}

std::vector<uint16_t> decodeReadHoldingResponse(const std::vector<uint8_t>& frame, uint16_t expectedTransactionId) {
    if (frame.size() < kMbapHeaderSize + 2) {
        throw std::runtime_error("trame Modbus trop courte");
    }
    if (get16(frame, 0) != expectedTransactionId) {
        throw std::runtime_error("identifiant de transaction inattendu");
    }
    const uint8_t function = frame[7];
    if (function & 0x80) {
        throw ModbusException(function & 0x7F, frame[8]);
    }
    if (function != kReadHoldingRegisters) {
        throw std::runtime_error("code fonction inattendu");
    }
    const std::size_t byteCount = frame[8];
    if (byteCount % 2 != 0 || frame.size() < kMbapHeaderSize + 2 + byteCount) {
        throw std::runtime_error("nombre d'octets incohérent");
    }
    std::vector<uint16_t> values;
    for (std::size_t i = 0; i < byteCount; i += 2) {
        values.push_back(get16(frame, kMbapHeaderSize + 2 + i));
    }
    return values;
}

ReadRequest decodeReadHoldingRequest(const std::vector<uint8_t>& frame) {
    if (frame.size() < kMbapHeaderSize + 5) {
        throw std::runtime_error("requête Modbus trop courte");
    }
    return ReadRequest{get16(frame, 0), frame[6], frame[7], get16(frame, 8), get16(frame, 10)};
}

std::vector<uint8_t> encodeReadHoldingResponse(const ReadRequest& request, const std::vector<uint16_t>& values) {
    auto out = mbap(request.transactionId, request.unitId, static_cast<uint16_t>(2 + values.size() * 2));
    out.push_back(kReadHoldingRegisters);
    out.push_back(static_cast<uint8_t>(values.size() * 2));
    for (uint16_t v : values) {
        put16(out, v);
    }
    return out;
}

std::vector<uint8_t> encodeExceptionResponse(const ReadRequest& request, uint8_t exceptionCode) {
    auto out = mbap(request.transactionId, request.unitId, 2);
    out.push_back(static_cast<uint8_t>(request.function | 0x80));
    out.push_back(exceptionCode);
    return out;
}

}  // namespace sobrio::modbus
