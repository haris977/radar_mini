#include "../include/etra.hpp"

void etraParser(etfRecord& etf,std::vector<etra> & data){
    if (etf.emitter_id < 0 || static_cast<std::size_t>(etf.emitter_id) >= data.size()) {
        return;
    }

    if (data[etf.emitter_id].emitter_id == -1) {
        data[etf.emitter_id].emitter_id = etf.emitter_id;
        data[etf.emitter_id].start_time_s = etf.time_s;
        data[etf.emitter_id].end_time_s = etf.time_s;
        data[etf.emitter_id].duration_s = 0;
        data[etf.emitter_id].pulse_count = 1;
        data[etf.emitter_id].freq_max_mhz = etf.freq_mhz;
        data[etf.emitter_id].freq_min_mhz = etf.freq_mhz;
        data[etf.emitter_id].freq_mean_mhz = etf.freq_mhz;
        data[etf.emitter_id].pw_max_us = etf.pw_us;
        data[etf.emitter_id].pw_min_us = etf.pw_us;
        data[etf.emitter_id].pw_mean_us = etf.pw_us;
        data[etf.emitter_id].amp_max_dbm = etf.amp_dbm;
        data[etf.emitter_id].amp_min_dbm = etf.amp_dbm;
        data[etf.emitter_id].amp_mean_dbm = etf.amp_dbm;
        return;
    }
    data[etf.emitter_id].end_time_s = etf.time_s;
    data[etf.emitter_id].duration_s = data[etf.emitter_id].end_time_s - data[etf.emitter_id].start_time_s;
    data[etf.emitter_id].pulse_count++;
    data[etf.emitter_id].freq_max_mhz = std::max(data[etf.emitter_id].freq_max_mhz,etf.freq_mhz);
    data[etf.emitter_id].freq_min_mhz = std::min(data[etf.emitter_id].freq_min_mhz,etf.freq_mhz);
    data[etf.emitter_id].freq_mean_mhz += etf.freq_mhz;
    data[etf.emitter_id].pw_max_us = std::max(data[etf.emitter_id].pw_max_us,etf.pw_us);
    data[etf.emitter_id].pw_min_us = std::min(data[etf.emitter_id].pw_min_us,etf.pw_us);
    data[etf.emitter_id].pw_mean_us += etf.pw_us;
    data[etf.emitter_id].amp_max_dbm = std::max(data[etf.emitter_id].amp_max_dbm,etf.amp_dbm);
    data[etf.emitter_id].amp_min_dbm = std::min(data[etf.emitter_id].amp_min_dbm,etf.amp_dbm);
    data[etf.emitter_id].amp_mean_dbm += etf.amp_dbm;
    return;
}
