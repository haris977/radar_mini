#pragma once 
#include <vector>
#include "../../include/pdw.hpp"
#include "../../include/nav.hpp"

class cluster{
public:
    std::vector<pdwRecord> rowStore;
};

class clusterFreq{
public:
    double freqmax;
    double freqmin;
    double freqcenter;
    std::vector<pdwRecord> rowStore;
    bool canAccept(double freq,double tolrance) const{
        double new_min = std::min(freqmin,freq);
        double new_max = std::max(freqmax,freq);
        return (new_max-new_min)<=2.0*tolrance;
    }
    void addFreq(pdwRecord pdw,double freq){
        freqmin = std::min(freqmin,freq);
        freqmax = std::max(freqmax,freq);
        freqcenter = (freqmin+freqmax)/2.0;
        rowStore.push_back(pdw);
    }
};

class clusterAoa{
public:
    double aoamax;
    double aoamin;
    double aoacenter;
    std::vector<pdwRecord> rowStore;
    bool canAccept(double aoa,double tolrance) const{
        double new_min = std::min(aoamin,aoa);
        double new_max = std::max(aoamax,aoa);
        return (new_max-new_min)<=2.0*tolrance;
    }
    void addFreq(pdwRecord pdw,double aoa){
        aoamin = std::min(aoamin,aoa);
        aoamax = std::max(aoamax,aoa);
        aoacenter = (aoamin+aoamax)/2.0;
        rowStore.push_back(pdw);
    }
};

class clusterPw{
public:
    double pwmax;
    double pwmin;
    double pwcenter;
    std::vector<pdwRecord> rowStore;
    bool canAccept(double pw,double tolrance) const{
        double new_min = std::min(pwmin,pw);
        double new_max = std::max(pwmax,pw);
        return (new_max-new_min)<=2.0*tolrance;
    }
    void addFreq(pdwRecord pdw,double pw){
        pwmin = std::min(pwmin,pw);
        pwmax = std::max(pwmax,pw);
        pwcenter = (pwmin+pwmax)/2.0;
        rowStore.push_back(pdw);
    }
};

std::vector<clusterFreq> clusterByFreq(std::vector<pdwRecord>& pulse,double tolrance);
std::vector<clusterAoa> clusterByAoa(clusterFreq& pulse,double tolrance);
std::vector<clusterPw> clusterByPw(clusterAoa& pulse,double tolrance);