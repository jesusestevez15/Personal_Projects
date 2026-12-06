#pragma once

#include <map>
#include <string>

#include "libs/flight_software_functions.hpp"

// Telemetry class for reading telemetry data from CSV lines
class Telemetry {
    public:
        // Read telemetry data from a CSV line and populate the telemetry map
        void telemetryFromCSVLine(
            const std::string& line,
            std::map<std::string, FlightComputer::FlightState>& telemetry);
};