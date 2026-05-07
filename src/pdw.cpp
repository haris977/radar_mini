#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include <exception>
#include "../include/pdw.hpp"

namespace {
double normalizePdwTime(double current) {
    static double first = -1.0;
    if (first < 0.0) {
        first = current;
    }
    return current - first;
}
}

pdwRecord::~pdwRecord() = default;

bool isValid(const pdwRecord& p) {
    (void)p;
    return true;
}

bool pdwParser(const std::vector<std::string>& p, pdwRecord& pdw) {
    if (p.size() < 27) return false;

    try {
        const double toaUs = std::stod(p[0]);
        const double timeSecRaw = std::stod(p[8]);
        pdw.time           = normalizePdwTime(timeSecRaw);
        pdw.freqMHz        = std::stod(p[1]);
        pdw.pwUs           = std::stod(p[2]);
        pdw.ampDbm         = std::stod(p[3]);
        pdw.directionDeg   = std::stod(p[4]);
        pdw.dfQuality      = std::stoi(p[5]);
        pdw.jammerBlanking = std::stoi(p[6]);
        pdw.bandwidthMHz   = std::stod(p[7]);
        pdw.timeSec        = timeSecRaw;
        pdw.lat            = std::stod(p[9]);
        pdw.lon            = std::stod(p[10]);
        pdw.trueHeading    = std::stod(p[11]);
        pdw.roll           = std::stod(p[12]);
        pdw.pitch          = std::stod(p[13]);
        pdw.pwFlag         = std::stoi(p[14]);
        pdw.rollFlag       = std::stoi(p[15]);
        pdw.pitchFlag      = std::stoi(p[16]);
        pdw.navValid       = std::stoi(p[17]);
        pdw.dfValid        = std::stoi(p[18]);
        pdw.ch1Amp         = std::stod(p[19]);
        pdw.ch2Amp         = std::stod(p[20]);
        pdw.ch3Amp         = std::stod(p[21]);
        pdw.ch4Amp         = std::stod(p[22]);
        pdw.ampInvalid     = std::stoi(p[23]);
        pdw.totalHitCount  = std::stoi(p[24]);
        pdw.maxHitCount    = std::stoi(p[25]);
        pdw.dfMaxHitBin    = std::stoi(p[26]);
        (void)toaUs;
        return true;
    }
    catch (const std::exception&) {
        return false;
    }
}

bool firsLineParser(std::vector<pdwRecord>& p, pdwRecord& data, std::ifstream& pdwfile) {
    std::string line;
    if (!std::getline(pdwfile, line)) {
        return false;
    }
    if (line.empty()) {
        return false;
    }
    std::stringstream ss(line);
    std::string cell;
    std::vector<std::string> row;
    while (std::getline(ss, cell, ',')) {
        cell.erase(std::remove_if(cell.begin(), cell.end(), [](unsigned char ch) {
            return std::isspace(ch) != 0;
        }), cell.end());
        row.push_back(cell);
    }
    if (!pdwParser(row, data)) {
        return false;
    }
    p.push_back(data);
    return true;
}

void printPulse(const pdwRecord& p) {
    std::cout << "time: " << p.time << std::endl;
    std::cout << "freqMHz: " << p.freqMHz << std::endl;
    std::cout << "pwUs: " << p.pwUs << std::endl;
    std::cout << "ampDbm: " << p.ampDbm << std::endl;
    std::cout << "directionDeg: " << p.directionDeg << std::endl;
    std::cout << "dfQuality: " << p.dfQuality << std::endl;
    std::cout << "jammerBlanking: " << p.jammerBlanking << std::endl;
    std::cout << "bandwidthMHz: " << p.bandwidthMHz << std::endl;
    std::cout << "timeSec: " << p.timeSec << std::endl;
    std::cout << "lat: " << p.lat << std::endl;
    std::cout << "lon: " << p.lon << std::endl;
    std::cout << "trueHeading: " << p.trueHeading << std::endl;
    std::cout << "roll: " << p.roll << std::endl;
    std::cout << "pitch: " << p.pitch << std::endl;
    std::cout << "pwFlag: " << p.pwFlag << std::endl;
    std::cout << "rollFlag: " << p.rollFlag << std::endl;
    std::cout << "pitchFlag: " << p.pitchFlag << std::endl;
    std::cout << "navValid: " << p.navValid << std::endl;
    std::cout << "dfValid: " << p.dfValid << std::endl;
    std::cout << "ch1Amp: " << p.ch1Amp << std::endl;
    std::cout << "ch2Amp: " << p.ch2Amp << std::endl;
    std::cout << "ch3Amp: " << p.ch3Amp << std::endl;
    std::cout << "ch4Amp: " << p.ch4Amp << std::endl;
    std::cout << "ampInvalid: " << p.ampInvalid << std::endl;
    std::cout << "totalHitCount: " << p.totalHitCount << std::endl;
    std::cout << "maxHitCount: " << p.maxHitCount << std::endl;
    std::cout << "dfMaxHitBin: " << p.dfMaxHitBin << std::endl;
    std::cout << "---------------------------" << std::endl;
}
