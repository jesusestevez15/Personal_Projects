// FLIGHT COMPUTER CLASS
#pragma once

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
            bool isBatteryLow;   // true if battery level is below a certain threshold, false otherwise
        };

        // FlightComputer constructor
        FlightComputer();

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
        FlightMode currentMode_;
        FlightState currentTelemetry_;
};