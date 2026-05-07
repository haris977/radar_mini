//update the lut table for next iteration and insert the values if some index are not present
#include "../uinclude/lut.hpp"

static int indexer = 0;

std::pair<bool, int> valid (pdwRecord& it, std::vector<lut>& lastValues){
    if (lastValues.size()==0){
        return {false,-1};
    }
    double freq = it.freqMHz;
    double aoa  = it.directionDeg;
    double pwus = it.pwUs;
    double time = it.time;
    bool flag = false;
    int i = 0;
    for (i ;i<lastValues.size();i++){
        if ((freq>=lastValues[i].freq-3 && freq<=lastValues[i].freq+3) && (aoa>=lastValues[i].aoa-2 && aoa<=lastValues[i].aoa+2)){
            if (pwus>10){
                if (pwus>=lastValues[i].pw-2 && pwus<=lastValues[i].pw+2){
                    return {true,i};
                }
                continue;
            }
            if (pwus>=lastValues[i].pw-0.2 && pwus<=lastValues[i].pw+0.2){
                return {true,i};
            }
        }
    }
    return {false,-1};
}

int ispresentt(clusterPw& pw, std::vector<lut>& lastValues){
    pdwRecord it = pw.rowStore.back();
    double freq = it.freqMHz;
    double aoa  = it.directionDeg;
    double pwus = it.pwUs;
    double time = it.time;
    std::pair<bool,int> getValue = valid(it,lastValues);
    bool flag = getValue.first;
    int index = getValue.second;
    if (flag){
        pdwRecord storage = pw.rowStore.back(); 
        double freqs = storage.freqMHz;
        double aoas = storage.directionDeg;
        double pwuss = storage.pwUs;
        double times = storage.time;
        lastValues[index].time = times;
        lastValues[index].aoa = aoas;
        lastValues[index].pw = pwuss;
        lastValues[index].freq = freqs;
        return lastValues[index].index;
    }
    else{
        lut data{};
        data.time = time; 
        data.freq = freq;
        data.pw = pwus;
        data.aoa = aoa;
        data.index = indexer;
        lastValues.push_back(data);
        indexer++;
        return data.index;
    }
}
