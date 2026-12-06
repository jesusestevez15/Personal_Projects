#include "libs/flight_software_functions.hpp"
#include "libs/parse_config.hpp"
#include "libs/parse_telemetry.hpp"

#include <exception>
#include <fstream>
#include <iostream>
#include <map>
#include <string>

int main() {
    ConfigParser configParser;
    FlightSoftwareConfig config;
    try {
        config = configParser.parseConfig("cpp/config/flight_software_config.yaml");
    } catch (const std::exception& error) {
        std::cerr << "Configuration error: " << error.what() << std::endl;
        return 1;
    }

    // Initialize the flight computer and set it to SAFETY mode
    FlightComputer flightComputer(config);
    flightComputer.setFlightMode(FlightComputer::FlightMode::SAFETY);

    // Parse the telemetry CSV file and load the data into the flight computer
    TelemetryParser telemetryParser(config);
    std::map<std::string, FlightComputer::FlightState> telemetryMap;
    telemetryParser.parseTelemetry(telemetryMap);

    // Read telemetry data from the CSV file
    for (const auto& [timestamp, state] : telemetryMap) {
        flightComputer.loadTelemetry(state);
        std::cout << "Telemetry loaded for timestamp: " << timestamp << std::endl;
        flightComputer.checkTelemetry();
        flightComputer.updateFlightMode();
    }
}
