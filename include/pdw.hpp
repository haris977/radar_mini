#pragma once 
#include <cstdint>
#include <vector>
#include <sstream>
#include <memory>
#include <fstream>

class pdwRecord{
public:
    double   time;
    double   freqMHz;
    double   pwUs;
    double   ampDbm;
    double   directionDeg;
    int      dfQuality;
    int      jammerBlanking;
    double   bandwidthMHz;
    double   timeSec;
    double   lat;
    double   lon;
    double   trueHeading;
    double   roll;
    double   pitch;
    int      pwFlag;
    int      rollFlag;
    int      pitchFlag;
    int      navValid;
    int      dfValid;
    double   ch1Amp;
    double   ch2Amp;
    double   ch3Amp;
    double   ch4Amp;         
    int      ampInvalid;     
    int      totalHitCount;
    int      maxHitCount;
    int      dfMaxHitBin;
    ~pdwRecord();
};

bool isValid(const pdwRecord& p);
bool pdwParser(const std::vector<std::string>& p, pdwRecord& pdw);
bool firsLineParser(std::vector<pdwRecord>& p, pdwRecord& data, std::ifstream& pdwfile);
void printPulse(const pdwRecord& p);
