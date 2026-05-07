#pragma once 
#include <cstdint>
#include <vector>
#include <string>
#include <memory>

class navRecord{
public:
    double time;
    double lat;
    double lon;
    double alti;
    double yaw;
    double pitch;
    double roll;
    ~navRecord();
};

double normalizeTime(double current);
bool navParser(const std::vector<std::string>& nav, navRecord& navParameter);
