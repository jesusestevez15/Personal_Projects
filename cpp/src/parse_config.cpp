#include "libs/parse_config.hpp"

#include <cmath>
#include <fstream>
#include <sstream>
#include <stdexcept>

FlightSoftwareConfig ConfigParser::parseConfig(const std::string& filePath) const {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open configuration file: " + filePath);
    }

    FlightSoftwareConfig config;
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream lineStream(line);
        std::string key;
        std::string value;
        if (!(lineStream >> key)) {
            continue;
        }
        lineStream >> value;

        if (key == "exclude_nan_rows:") {
            if (value == "true") {
                config.exclude_nan_rows = true;
            } else if (value == "false") {
                config.exclude_nan_rows = false;
            } else if (!value.empty()) {
                throw std::runtime_error("exclude_nan_rows must be true or false.");
            }
        } else if (key == "battery_safety_threshold_pct:") {
            if (!value.empty()) {
                config.battery_safety_threshold_pct = std::stod(value);
            }
        } else if (key == "battery_nominal_threshold_pct:") {
            if (!value.empty()) {
                config.battery_nominal_threshold_pct = std::stod(value);
            }
        } else if (key == "battery_image_min_pct:") {
            if (!value.empty()) {
                config.battery_image_min_pct = std::stod(value);
            }
        }
    }

    if (!std::isfinite(config.battery_safety_threshold_pct) ||
        !std::isfinite(config.battery_nominal_threshold_pct) ||
        !std::isfinite(config.battery_image_min_pct) ||
        config.battery_safety_threshold_pct < 0.0 ||
        config.battery_safety_threshold_pct >= config.battery_nominal_threshold_pct ||
        config.battery_nominal_threshold_pct >= config.battery_image_min_pct ||
        config.battery_image_min_pct > 100.0) {
        throw std::runtime_error(
            "Battery thresholds must satisfy 0 <= safety < nominal < image <= 100.");
    }

    return config;
}