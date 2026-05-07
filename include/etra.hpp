#include <string>
#include <cstdint>
#include "etf.hpp"
#include <algorithm>
#include <vector>
struct etra {
    int emitter_id =-1; 
    double start_time_s = -1;
    double end_time_s  = -1;
    double duration_s = 0;
    uint32_t pulse_count = 0;
    double freq_mean_mhz = 0;
    double freq_min_mhz = 1e9;
    double freq_max_mhz = -5;
    double pw_mean_us = 0;
    double pw_min_us = 1e9;
    double pw_max_us = -1;
    double amp_mean_dbm = 0;
    double amp_min_dbm = 1e9;
    double amp_max_dbm = -1e9;
};

void etraParser(etfRecord& etf,std::vector<etra> & data);