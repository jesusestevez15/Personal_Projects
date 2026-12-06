#pragma once

#include "libs/flight_software_functions.hpp"
#include "libs/parse_config.hpp"

#include <map>
#include <string>

// Telemetry class for reading telemetry data from CSV lines
class Telemetry {
public:
    explicit Telemetry(FlightSoftwareConfig config);

    void telemetryFromCSVLine(
        const std::string& line,
        std::map<std::string, FlightComputer::FlightState>& telemetry);

private:
    FlightSoftwareConfig config_;
};