#pragma once
#include <cstdint>
#include "./nav.hpp"
#include "./pdw.hpp"
#include <vector>
#include <sstream>
#include <memory>
#include <fstream>
#include "../utils/uinclude/lut.hpp"
class etfRecord {
public:
    int      emitter_id;
    double   time_s;
    double   toa_us;
    double   freq_mhz;
    double   pw_us;
    double   amp_dbm;
    double   bw_mhz;
    double   direction_deg;
    int      df_quality;
    double   lat_deg;
    double   lon_deg;
    double   alt_m;
    double   heading_deg;
    double   roll_deg;
    double   pitch_deg;
    int      nav_valid;
    int      df_valid;
    int      amp_invalid;
    double   ch1_amp_dbm;
    double   ch2_amp_dbm;
    double   ch3_amp_dbm;
    double   ch4_amp_dbm;
    ~etfRecord() = default;
};

bool isValidETF(const etfRecord& e);
// bool etfParser(const std::vector<std::string>& row, etfRecord& etra);
bool etfParser(int index,const std::vector<pdwRecord>& pw,std::ofstream & emitter);
bool etfParserDebug(int index,const std::vector<pdwRecord>& pw,std::ofstream & emitter,std::vector<lut> & lookUpTable);
void printETF(const etfRecord& e);
etfRecord parseRow(const std::vector<std::string>& row);
