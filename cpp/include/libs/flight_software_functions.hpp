// FLIGHT COMPUTER CLASS
#pragma once
#include <iosfwd>

#include "libs/parse_config.hpp"

// FlightComputer class definition
class FlightComputer {
    public:
        // Flight modes for the flight computer
        enum class FlightMode {
            SAFETY,
            NOMINAL,
            TAKING_IMAGES
        };

        // FlightState struct to hold telemetry data
        struct FlightState {
            double altitude;     // in meters
            double velocity;     // in meters per second
            double acceleration; // in meters per second squared
            double attitude;     // in degrees (0-360)
            double temperature;  // in Kelvin
            double batteryLevel; // in percentage (0-100)
        };

        // FlightComputer constructor
        explicit FlightComputer(FlightSoftwareConfig config = {});

        // Get the current flight mode and state
        FlightMode mode() const;
        const FlightState& state() const;
        
        // Functions
        void setFlightMode(FlightMode mode);
        void updateFlightMode();
        void loadTelemetry(const FlightState& telemetry);
        void checkTelemetry() const;
        void checkBatteryLevel() const;
        void takeImages(int& counter);
        void adjustBatteryLevel(double change);
        bool isSafetyMode() const;
        bool isNominalMode() const;
        bool isTakingImagesMode() const;

    private:
        // Private member variables
        FlightSoftwareConfig config_;
        FlightMode currentMode_;
        FlightState currentTelemetry_;
};

std::ostream& operator<<(std::ostream& os, FlightComputer::FlightMode mode);