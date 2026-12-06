#pragma once

#include <string>

struct FlightSoftwareConfig {
    bool exclude_nan_rows = true;
    double battery_safety_threshold_pct = 20.0;
    double battery_nominal_threshold_pct = 40.0;
    double battery_image_min_pct = 80.0;
};

class ConfigParser {
public:
    FlightSoftwareConfig parseConfig(const std::string& filePath) const;
};