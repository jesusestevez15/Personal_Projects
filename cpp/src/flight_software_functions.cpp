#include "libs/flight_software_functions.hpp"

#include <iostream>

// FlightComputer class implementation
FlightComputer::FlightComputer(FlightSoftwareConfig config)
    : config_(config),
      currentMode_(FlightMode::SAFETY),
      currentTelemetry_{0.0, 0.0, 0.0, 0.0, 0.0, 0.0} {}

std::ostream& operator<<(std::ostream& os, FlightComputer::FlightMode mode) {
    switch (mode) {
        case FlightComputer::FlightMode::SAFETY:
            return os << "SAFETY";
        case FlightComputer::FlightMode::NOMINAL:
            return os << "NOMINAL";
        case FlightComputer::FlightMode::TAKING_IMAGES:
            return os << "TAKING_IMAGES";
    }

    return os << "UNKNOWN";
}

// FlightComputer member function implementations:
// Get the current flight mode
FlightComputer::FlightMode FlightComputer::mode() const {
    return currentMode_;
}

// Get the current flight state
const FlightComputer::FlightState& FlightComputer::state() const {
    return currentTelemetry_;
}

// Set the flight mode: it can be SAFETY, NOMINAL, or TAKING_IMAGES
void FlightComputer::setFlightMode(FlightMode mode) {
    currentMode_ = mode;
    std::cout << "Flight computer set to " <<
    (currentMode_ == FlightMode::SAFETY ? "SAFETY" :
    (currentMode_ == FlightMode::NOMINAL ? "NOMINAL" : "TAKING_IMAGES")) <<
    " mode.\n" << std::endl;
}

// Load telemetry data into the flight computer
void FlightComputer::loadTelemetry(const FlightState& telemetry) {
    currentTelemetry_ = telemetry;
}

// Check the telemetry data and print it to the console
void FlightComputer::checkTelemetry() const {
    std::cout << "Current Flight State:\n"
              << "Altitude: " << currentTelemetry_.altitude << " m\n"
              << "Velocity: " << currentTelemetry_.velocity << " m/s\n"
              << "Acceleration: " << currentTelemetry_.acceleration << " m/s^2\n"
              << "Attitude: " << currentTelemetry_.attitude << " degrees\n"
              << "Temperature: " << currentTelemetry_.temperature << " K\n"
              << "Battery Level: " << currentTelemetry_.batteryLevel << "%\n\n";
}  

// Check if the flight computer is in SAFETY mode
bool FlightComputer::isSafetyMode() const {
    return currentMode_ == FlightMode::SAFETY;
}

// Check if the flight computer is in NOMINAL mode
bool FlightComputer::isNominalMode() const {
    return currentMode_ == FlightMode::NOMINAL;
}

// Check if the flight computer is in TAKING_IMAGES mode
bool FlightComputer::isTakingImagesMode() const {
    return currentMode_ == FlightMode::TAKING_IMAGES;
}

// Check the battery level and print it to the console
void FlightComputer::checkBatteryLevel() const {
    std::cout << "Battery level is " << currentTelemetry_.batteryLevel << "%." << "\n" << std::endl;
}

// Update the flight mode based on the current telemetry data
void FlightComputer::updateFlightMode() {
    if (currentTelemetry_.batteryLevel < config_.battery_safety_threshold_pct &&
        currentMode_ != FlightMode::SAFETY) {
        std::cout << "Battery is very low. Switching to SAFETY mode.\n" << std::endl;
        currentMode_ = FlightMode::SAFETY;
    }

    if (currentTelemetry_.batteryLevel > config_.battery_safety_threshold_pct) {
        if (currentTelemetry_.batteryLevel > config_.battery_image_min_pct &&
            currentMode_ != FlightMode::TAKING_IMAGES) {
            std::cout << "Battery level is sufficient. Switching to TAKING_IMAGES mode.\n" << std::endl;
            currentMode_ = FlightMode::TAKING_IMAGES;
        }

        if (currentTelemetry_.batteryLevel < config_.battery_nominal_threshold_pct &&
            currentMode_ != FlightMode::NOMINAL) {
            std::cout << "Battery level is low. Switching to NOMINAL mode.\n" << std::endl;
            currentMode_ = FlightMode::NOMINAL;
        }
    }
}

// Take images and increment the counter
void FlightComputer::takeImages(int& counter) {
    std::cout << "Taking images...\n" << std::endl;
    ++counter;
}

// Adjust the battery level by a specified change (positive or negative)
void FlightComputer::adjustBatteryLevel(double change) {
    currentTelemetry_.batteryLevel += change;
}