#include "libs/parse_telemetry.hpp"
#include "libs/read_telemetry.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>

TelemetryParser::TelemetryParser(FlightSoftwareConfig config)
    : config_(config) {}

void TelemetryParser::parseTelemetry(std::map<std::string, FlightComputer::FlightState>& telemetryMap) {
    // Implementation for parsing telemetry
    // Open the telemetry CSV file
    std::ifstream file("cpp/inputs/telemetry_example.csv");
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open telemetry file");
    }

    // Read the header line
    std::string headerLine;
    if (!std::getline(file, headerLine)) {
        throw std::runtime_error("Failed to read header line from telemetry file");
    }

    // Read telemetry data from the CSV file
    Telemetry telemetryReader(config_);
    std::size_t lineNumber = 1;
    std::string line;
    while (std::getline(file, line)) {
        ++lineNumber;
        // Parse the telemetry line
        try {
            telemetryReader.telemetryFromCSVLine(line, telemetryMap);
        } catch (const std::invalid_argument& error) {
            std::cerr << "Invalid telemetry at CSV line " << lineNumber
                      << ": " << error.what() << std::endl;
            throw; // Rethrow the exception to propagate the error
        } catch (const std::out_of_range& error) {
            std::cerr << "Telemetry value out of range at CSV line " << lineNumber
                      << ": " << error.what() << std::endl;
            throw; // Rethrow the exception to propagate the error
        }
    }
}