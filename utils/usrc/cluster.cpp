//create the cluster of freq, aoa, pw then compare with lut to assigned the probable values and update the ETF file
#include <algorithm>
#include <cmath>
#include <sstream>
#include "../uinclude/cluster.hpp"
#include <vector>
#include "../../include/pdw.hpp"

std::vector<clusterFreq> clusterByFreq(std::vector<pdwRecord>& pulse,double tolrance){
    std::vector<clusterFreq> clusters;
    for (int i = 0;i<pulse.size();i++){
        double freq = pulse[i].freqMHz;
        bool assigned = false;
        for (auto & it : clusters){
            if (it.canAccept(freq,tolrance)){
                it.addFreq(pulse[i],freq);
                assigned = true;
                break;
            }
        }
        if (!assigned){
            std::unique_ptr<clusterFreq> newFreq = std::make_unique<clusterFreq>();
            newFreq->freqmin = freq;
            newFreq->freqmax = freq;
            newFreq->freqcenter = freq;
            newFreq->rowStore.push_back(pulse[i]);
            clusters.push_back(*newFreq);
        }
    }
    return clusters;
}

std::vector<clusterAoa> clusterByAoa(clusterFreq& pulse,double tolrance){
    std::vector<clusterAoa> clusters;
    for (int i = 0;i<pulse.rowStore.size();i++){
        double aoa = pulse.rowStore[i].directionDeg;
        bool assigned = false;
        for (auto & it : clusters){
            if (it.canAccept(aoa,tolrance)){
                it.addFreq(pulse.rowStore[i],aoa);
                assigned = true;
                break;
            }
        }
        if (!assigned){
            std::unique_ptr<clusterAoa> newAoa = std::make_unique<clusterAoa>();
            newAoa->aoamin = aoa;
            newAoa->aoamax = aoa;
            newAoa->aoacenter = aoa;
            newAoa->rowStore.push_back(pulse.rowStore[i]);
            clusters.push_back(*newAoa);
        }
    }
    return clusters;
}

std::vector<clusterPw> clusterByPw(clusterAoa& pulse,double tolrance){
    std::vector<clusterPw> clusters;
    for (int i = 0;i<pulse.rowStore.size();i++){
        double pw = pulse.rowStore[i].pwUs;
        bool assigned = false;
        for (auto & it : clusters){
            if (it.canAccept(pw,tolrance)){
                it.addFreq(pulse.rowStore[i],pw);
                assigned = true;
                break;
            }
        }
        if (!assigned){
            std::unique_ptr<clusterPw> newPw = std::make_unique<clusterPw>();
            newPw->pwmin = pw;
            newPw->pwmax = pw;
            newPw->pwcenter = pw;
            newPw->rowStore.push_back(pulse.rowStore[i]);
            clusters.push_back(*newPw);
        }
    }
    return clusters;
}
