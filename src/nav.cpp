#include <string>
#include <vector>
#include <exception>
#include "../include/nav.hpp"

navRecord::~navRecord() = default;

double normalizeTime(double current) {
    static double first = -1;

    if (first == -1) {
        first = current;
    }

    return current - first;
}

bool navParser(const std::vector<std::string>& nav, navRecord& navParameter) {
    if (nav.size() < 7) {
        return false;
    }

    try {
        double timer = std::stod(nav[0]);
        navParameter.time = normalizeTime(timer);
        navParameter.lat = std::stod(nav[1]);
        navParameter.lon = std::stod(nav[2]);
        navParameter.alti = std::stod(nav[3]);
        navParameter.yaw = std::stod(nav[4]);
        navParameter.pitch = std::stod(nav[5]);
        navParameter.roll = std::stod(nav[6]);
        return true;
    }
    catch (const std::exception&) {
        return false;
    }
}
