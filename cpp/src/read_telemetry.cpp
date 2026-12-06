#include "libs/read_telemetry.hpp"

#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {

// Trim leading and trailing whitespace from a string
std::string trim(const std::string& value) {
    const std::string whitespace = " \t\r\n";
    const std::size_t first = value.find_first_not_of(whitespace);
    if (first == std::string::npos) {
        return "";
    }

    const std::size_t last = value.find_last_not_of(whitespace);
    return value.substr(first, last - first + 1);
}

// Parse a string as a double, throwing an exception if the string is not a valid number
double parseNumber(const std::string& value) {
    std::size_t parsedLength = 0;
    const double number = std::stod(value, &parsedLength);
    if (parsedLength != value.size()) {
        throw std::invalid_argument("Invalid numeric CSV value: " + value);
    }
    return number;
}

}

Telemetry::Telemetry(FlightSoftwareConfig config)
    : config_(config) {}

// Read telemetry data from a CSV line and populate the telemetry map
void Telemetry::telemetryFromCSVLine(
    const std::string& line,
    std::map<std::string, FlightComputer::FlightState>& telemetry) {
    std::stringstream ss(line);
    const auto readField = [&ss]() {
        std::string value;
        if (!std::getline(ss, value, ',')) {
            throw std::invalid_argument("CSV row has fewer than 7 columns.");
        }
        return trim(value);
    };

    const std::string timestamp = readField();
    FlightComputer::FlightState state{};

    state.altitude = parseNumber(readField());
    state.velocity = parseNumber(readField());
    state.acceleration = parseNumber(readField());
    state.attitude = parseNumber(readField());
    state.temperature = parseNumber(readField());
    state.batteryLevel = parseNumber(readField());

    const char* nanColumn = nullptr;
    if (std::isnan(state.altitude)) {
        nanColumn = "altitude_m";
    } else if (std::isnan(state.velocity)) {
        nanColumn = "velocity_mps";
    } else if (std::isnan(state.acceleration)) {
        nanColumn = "acceleration_mps2";
    } else if (std::isnan(state.attitude)) {
        nanColumn = "attitude_deg";
    } else if (std::isnan(state.temperature)) {
        nanColumn = "temperature_K";
    } else if (std::isnan(state.batteryLevel)) {
        nanColumn = "battery_pct";
    }

    if (nanColumn != nullptr) {
        if(config_.exclude_nan_rows) {
            std::cerr << "Warning: skipping telemetry row for timestamp " << timestamp
                      << " because column " << nanColumn << " is NaN.\n"
                      << std::endl;
            return;
        } else {
            std::cout << "Warning: telemetry row for timestamp " << timestamp
                      << " has a NaN value in column " << nanColumn << ".\n"
                      << std::endl;
        }
    }

    std::string extraField;
    if (std::getline(ss, extraField, ',')) {
        throw std::invalid_argument("CSV row has more than 7 columns.");
    }

    if (!telemetry.emplace(timestamp, state).second) {
        throw std::invalid_argument("Duplicate telemetry timestamp: " + timestamp);
    }
}