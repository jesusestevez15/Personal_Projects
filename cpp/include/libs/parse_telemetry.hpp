#pragma once

#include "libs/flight_software_functions.hpp"
#include "libs/parse_config.hpp"

#include <map>
#include <string>

class TelemetryParser {
public:
    explicit TelemetryParser(FlightSoftwareConfig config);

    void parseTelemetry(
        std::map<std::string, FlightComputer::FlightState>& telemetryMap);

private:
    FlightSoftwareConfig config_;
};