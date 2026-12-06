#include "libs/flight_software_functions.hpp"
#include "libs/read_telemetry.hpp"

#include <fstream>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>

int main() {
    // Initialize the flight computer and set it to SAFETY mode
    FlightComputer flightComputer;
    flightComputer.setFlightMode(FlightComputer::FlightMode::SAFETY);

    // Open the telemetry CSV file
    std::ifstream file("inputs/telemetry_example.csv");
    if (!file.is_open()) {
        std::cerr << "Error opening telemetry file." << std::endl;
        return 1;
    }

    // Skip the header line
    std::string line;
    std::getline(file, line);

    // Read telemetry data from the CSV file
    Telemetry telemetryReader;
    std::map<std::string, FlightComputer::FlightState> telemetryMap;
    std::size_t lineNumber = 1;
    while (std::getline(file, line)) {
        ++lineNumber;
        // Parse the telemetry line
        try {
            telemetryReader.telemetryFromCSVLine(line, telemetryMap);
        } catch (const std::invalid_argument& error) {
            std::cerr << "Invalid telemetry at CSV line " << lineNumber
                      << ": " << error.what() << std::endl;
            return 1;
        } catch (const std::out_of_range& error) {
            std::cerr << "Telemetry value out of range at CSV line " << lineNumber
                      << ": " << error.what() << std::endl;
            return 1;
        }

        // Load the telemetry data into the flight computer
        const std::string timestamp = line.substr(0, line.find(','));
        const auto& state = telemetryMap.at(timestamp);
        flightComputer.loadTelemetry(state);

        // Check the telemetry and update the flight mode based on battery level
        std::cout << "Reading telemetry line " << lineNumber - 1 << "..." << std::endl;
        std::cout << "Telemetry loaded for timestamp: " << timestamp << std::endl;
        flightComputer.checkTelemetry();
        flightComputer.updateFlightMode();
    }
}
