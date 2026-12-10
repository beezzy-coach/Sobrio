#pragma once
// Format des messages MQTT, identique à celui du simulateur Python (voir le wiki, Simulateur et protocoles) :
//   topic   : <préfixe>/<atelier>/<machine>/power
//   message : {"ts": "2026-12-01T08:00:00Z", "power_kw": 12.5}

#include <chrono>
#include <string>

namespace sobrio {

std::string topicFor(const std::string& prefix, const std::string& workshop, const std::string& machine);

/// Horodatage ISO 8601 en UTC, à la seconde (« 2026-12-01T08:00:00Z »).
std::string isoUtc(std::chrono::system_clock::time_point t);

std::string powerMessage(std::chrono::system_clock::time_point t, double powerKw);

}  // namespace sobrio
