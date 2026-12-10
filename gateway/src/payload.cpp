#include "sobrio/payload.hpp"

#include <cmath>
#include <cstdio>
#include <ctime>

namespace sobrio {

std::string topicFor(const std::string& prefix, const std::string& workshop, const std::string& machine) {
    return prefix + "/" + workshop + "/" + machine + "/power";
}

std::string isoUtc(std::chrono::system_clock::time_point t) {
    const std::time_t secs = std::chrono::system_clock::to_time_t(t);
    std::tm utc{};
    gmtime_r(&secs, &utc);
    char buf[32];
    std::strftime(buf, sizeof buf, "%Y-%m-%dT%H:%M:%SZ", &utc);
    return buf;
}

std::string powerMessage(std::chrono::system_clock::time_point t, double powerKw) {
    char buf[96];
    // Deux décimales, comme le simulateur ; jamais de valeur négative (bruit de mesure autour de zéro)
    std::snprintf(buf, sizeof buf, "{\"ts\": \"%s\", \"power_kw\": %.2f}", isoUtc(t).c_str(),
                  std::fmax(0.0, powerKw));
    return buf;
}

}  // namespace sobrio
