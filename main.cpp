#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <system_error>
#include <chrono>
#include "include/nav.hpp"
#include "include/pdw.hpp"
#include "utils/uinclude/cluster.hpp"
#include "utils/uinclude/lut.hpp"
#include "include/etf.hpp"
#include "include/etra.hpp"
namespace {
std::vector<std::string> splitCsvTrimmed(const std::string& line) {
    std::stringstream ss(line);
    std::string cell;
    std::vector<std::string> row;
    while (std::getline(ss, cell, ',')) {
        cell.erase(std::remove_if(cell.begin(), cell.end(), [](unsigned char ch) {
            return std::isspace(ch) != 0;
        }), cell.end());
        row.push_back(cell);
    }
    return row;
}
}

int main() {
    // std::ifstream pdwfile(R"(C:\Haris\C++\excel_problem\size_reducer\output_1.csv)");
    std::ifstream pdwfile(R"(C:\Users\Admin\Downloads\Test_5_5A80\Test_5_5A80.csv)");
    std::ifstream navfile(R"(C:\Users\Admin\Downloads\Test_5_5A80\Test_5_5A80_NavData.csv)");
    std::error_code ec;
    std::filesystem::create_directories("output", ec);
    std::string emitterPath = "output/emitter_info_2.csv";
    std::ofstream emitter(emitterPath);
    std::ofstream lastvalue("output/analysis_2.csv");
    auto start = std::chrono::high_resolution_clock::now();
    if (!emitter.is_open()) {
        // Fallback when a process (e.g., spreadsheet app) locks emitter_info.csv
        const auto ts = std::chrono::system_clock::now().time_since_epoch().count();
        emitterPath = "output/emitter_info_" + std::to_string(ts) + ".csv";
        emitter.open(emitterPath);
        if (!emitter.is_open()) {
            std::cerr << "Error opening file: output/emitter_info.csv\n";
            std::cerr << "Current working directory: " << std::filesystem::current_path() << "\n";
            return 1;
        }
        std::cerr << "output/emitter_info.csv was locked; writing to " << emitterPath << "\n";
    }

    emitter 
    << "emitter_id,"
    << "time_s,"
    << "toa_us,"
    << "freq_mhz,"
    << "pw_us,"
    << "amp_dbm,"
    << "bw_mhz,"
    << "direction_deg,"
    << "df_quality,"
    << "lat_deg,"
    << "lon_deg,"
    << "alt_m,"
    << "heading_deg,"
    << "roll_deg,"
    << "pitch_deg,"
    << "nav_valid,"
    << "df_valid,"
    << "amp_invalid,"
    << "ch1_amp_dbm,"
    << "ch2_amp_dbm,"
    << "ch3_amp_dbm,"
    << "ch4_amp_dbm\n";

    if (!pdwfile.is_open() || !navfile.is_open()) {
        std::cerr << "Failed to open input files." << std::endl;
        std::cerr << "PDW path exists: "
                  << std::filesystem::exists(R"(C:\Users\Admin\Downloads\Test_5_5A80\Test_5_5A80.csv)")
                  << ", NAV path exists: "
                  << std::filesystem::exists(R"(C:\Users\Admin\Downloads\Test_5_5A80\Test_5_5A80_NavData.csv)")
                  << std::endl;
        return 1;
    }

    pdwRecord pdwPrev{};
    bool hasPdwPrev = false;
    std::string navValue;
    int navRowsParsed = 0;
    int pdwRowsParsed = 0;
    int clusterRowsPrinted = 0;
{
    std::vector<lut> indexRecord;
    while (std::getline(navfile, navValue)) {
        if (navValue.empty()) {
            continue;
        }

        std::vector<std::string> navRowVec = splitCsvTrimmed(navValue);
        if (navRowVec.size() < 7) {
            continue;
        }

        navRecord navData{};
        if (!navParser(navRowVec, navData)) {
            continue;
        }
        navRowsParsed++;
        double start = navData.time;
        double end = start + 0.1;
        std::vector<pdwRecord> pdwData;

        pdwRecord pdwfirstline{};
        if (!hasPdwPrev) {
            while (firsLineParser(pdwData, pdwfirstline, pdwfile) == false) {
                if (pdwfile.eof()) break;
            }
            if (pdwData.empty()) {
                break;
            }
            pdwRowsParsed++;
        }
        else {
            pdwData.push_back(pdwPrev);
        }

        while (!pdwData.empty() && pdwData.back().time < start) {
            pdwData.pop_back();
            while (firsLineParser(pdwData, pdwfirstline, pdwfile) == false) {
                if (pdwfile.eof()) break;
            }
            if (pdwData.empty()) {
                break;
            }
            pdwRowsParsed++;
        }

        while (!pdwData.empty() && pdwData.back().time <= end) {
            std::size_t before = pdwData.size();
            while (firsLineParser(pdwData, pdwfirstline, pdwfile) == false) {
                if (pdwfile.eof()) break;
            }
            if (pdwData.size() == before) {
                break;
            }
            pdwRowsParsed++;
        }

        if (!pdwData.empty()) {
            pdwPrev = pdwData.back();
            hasPdwPrev = true;
            pdwData.pop_back();
        }

        std::vector<clusterFreq> freqCluster = clusterByFreq(pdwData,5.0);
        // std::vector<clusterAoa> aoaCluster ;
        // std::vector<std::vector<clusterAoa>> aoaCluster;
        int cnt = 0;
        for (auto& it : freqCluster) {
            // for (auto& i : it.rowStore) {
            //     if (clusterRowsPrinted%5000==0){
            //         std::cout<<"navtime: "<<navData.time<<" cluster size : "<<freqCluster.size()<<std::endl;
            //         std::cout<<"size of pdw data and nav: "<< pdwData.size()<<" "<<std::endl;
            //         std::cout <<"counter: "<< cnt << " max " << it.freqmax << " min " << it.freqmin << " center " << it.freqcenter << std::endl;
            //         printPulse(i);
            //     }
            //     clusterRowsPrinted++;
            // }
            // cnt++;
            std::vector<clusterAoa> temp;
            temp = clusterByAoa(it,2);
            for (auto & aoaGroup : temp){
                std::vector<clusterPw> pwCluster;
                double freqrange = aoaGroup.rowStore.front().freqMHz;
                if (freqrange>8500){
                    pwCluster = clusterByPw(aoaGroup,2);
                }
                else{
                    pwCluster = clusterByPw(aoaGroup,0.2);
                }
                for (clusterPw& pww: pwCluster){
                    int index = ispresentt(pww,indexRecord);
                    
                    etfParser(index,pww.rowStore,emitter);
                    // etfParserDebug(index,pww.rowStore,emitter,indexRecord);
                }
            }
        }
    }
}
emitter.close();
std::ifstream emitter_read(emitterPath);
if (!emitter_read.is_open()) {
    std::cerr << "Failed to open input files." << std::endl;
    return 1;
}
if (!lastvalue.is_open()){
    std::cerr<<" Failed to open analysis file for writing "<<std::endl;
    return 1;
}
std::vector<etra> lastData(200);
{
    lastvalue 
        << "emitter_id,"
        << "start_time_s,"
        << "end_time_s,"
        << "duration_s,"
        << "pulse_count,"
        << "freq_mean_mhz,"
        << "freq_std_mhz,"
        << "freq_min_mhz,"
        << "freq_max_mhz,"
        << "pw_mean_us,"
        << "pw_std_us,"
        << "pw_min_us,"
        << "pw_max_us,"
        << "amp_mean_dbm,"
        << "amp_std_dbm,"
        << "amp_min_dbm,"
        << "amp_max_dbm,"
        <<"\n";
    std::string line;

    if (emitter_read.good()) {
        std::getline(emitter_read, line); 
    }
    
    while (std::getline(emitter_read, line)) {
        if (line.empty()) continue;
        std::vector<std::string> row = splitCsvTrimmed(line);
        etfRecord current_pulse = parseRow(row);
        etraParser(current_pulse,lastData);
    }
}
for (int i = 0;i<200;i++){
    if (lastData[i].emitter_id==-1){
        break;
    }
    lastData[i].freq_mean_mhz /= lastData[i].pulse_count;
    lastData[i].pw_mean_us    /= lastData[i].pulse_count;
    lastData[i].amp_mean_dbm  /= lastData[i].pulse_count;
    if (lastData[i].start_time_s != -1 && lastData[i].end_time_s != -1) {
        lastData[i].duration_s = lastData[i].end_time_s - lastData[i].start_time_s;
    }
    lastvalue 
    << lastData[i].emitter_id << ","
    << lastData[i].start_time_s << ","
    << lastData[i].end_time_s << ","
    << lastData[i].duration_s << ","
    << lastData[i].pulse_count << ","
    << lastData[i].freq_mean_mhz << ","
    << lastData[i].freq_min_mhz << ","
    << lastData[i].freq_max_mhz << ","
    << lastData[i].pw_mean_us << ","
    << lastData[i].pw_min_us << ","
    << lastData[i].pw_max_us << ","
    << lastData[i].amp_mean_dbm << ","
    << lastData[i].amp_min_dbm << ","
    << lastData[i].amp_max_dbm << "\n";
}
lastvalue.close();
emitter_read.close();
std::cout << "Summary: nav_rows=" << navRowsParsed
<< ", pdw_rows=" << pdwRowsParsed
<< ", printed_pulses=" << clusterRowsPrinted << std::endl;
auto end = std::chrono::high_resolution_clock::now();
auto duration = std::chrono::duration_cast<std::chrono::seconds>(end - start);
std::cout<<duration.count()<<std::endl;
return 0;
}
