#include "../include/etf.hpp"

bool etfParserDebug(int index, const std::vector<pdwRecord> &pdws, std::ofstream &emitter,std::vector<lut> & lookUpTable) {

    if (!emitter.is_open()) return false;
    for (auto & pdw: pdws){
        emitter 
        << lookUpTable.size()<<","
            << index << ","               
            << pdw.timeSec << ","    
            << pdw.time << ","       
            << pdw.freqMHz << ","      
            << pdw.pwUs << ","      
            << pdw.ampDbm << ","      
            << pdw.bandwidthMHz << ","
            << pdw.directionDeg << ","      
            << pdw.dfQuality << ","      
            << pdw.lat << ","         
            << pdw.lon << ","         
            << 0 << ","
            << pdw.trueHeading << ","     
            << pdw.roll << ","         
            << pdw.pitch << ","         
            << pdw.navValid << ","      
            << pdw.dfValid << ","      
            << pdw.ampInvalid << ","      
            << pdw.ch1Amp << ","          
            << pdw.ch2Amp << ","          
            << pdw.ch3Amp << ","          
            << pdw.ch4Amp                
            << "\n";
    }
    return true;
}


bool etfParser(int index, const std::vector<pdwRecord> &pdws, std::ofstream &emitter) {

    if (!emitter.is_open()) return false;
    for (auto & pdw: pdws){
        emitter 
            << index << ","               
            << pdw.timeSec << ","    
            << pdw.time << ","       
            << pdw.freqMHz << ","      
            << pdw.pwUs << ","      
            << pdw.ampDbm << ","      
            << pdw.bandwidthMHz << ","
            << pdw.directionDeg << ","      
            << pdw.dfQuality << ","      
            << pdw.lat << ","         
            << pdw.lon << ","         
            << 0 << ","
            << pdw.trueHeading << ","     
            << pdw.roll << ","         
            << pdw.pitch << ","         
            << pdw.navValid << ","      
            << pdw.dfValid << ","      
            << pdw.ampInvalid << ","      
            << pdw.ch1Amp << ","          
            << pdw.ch2Amp << ","          
            << pdw.ch3Amp << ","          
            << pdw.ch4Amp                
            << "\n";
    }
    return true;
}


etfRecord parseRow(const std::vector<std::string>& row) {
    etfRecord record{}; 
    
    if (row.size() < 22) {
        return record;
    }
    record.emitter_id    = std::stoi(row[0]);
    record.time_s        = std::stod(row[1]);
    record.toa_us        = std::stod(row[2]);
    record.freq_mhz      = std::stod(row[3]);
    record.pw_us         = std::stod(row[4]);
    record.amp_dbm       = std::stod(row[5]);
    record.bw_mhz        = std::stod(row[6]);
    record.direction_deg = std::stod(row[7]);
    record.df_quality    = std::stoi(row[8]);
    record.lat_deg       = std::stod(row[9]);
    record.lon_deg       = std::stod(row[10]);
    record.alt_m         = std::stod(row[11]);
    record.heading_deg   = std::stod(row[12]);
    record.roll_deg      = std::stod(row[13]);
    record.pitch_deg     = std::stod(row[14]);
    record.nav_valid     = std::stoi(row[15]);
    record.df_valid      = std::stoi(row[16]);
    record.amp_invalid   = std::stoi(row[17]);
    record.ch1_amp_dbm   = std::stod(row[18]);
    record.ch2_amp_dbm   = std::stod(row[19]);
    record.ch3_amp_dbm   = std::stod(row[20]);
    record.ch4_amp_dbm   = std::stod(row[21]);

    return record;
}
