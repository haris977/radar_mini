#pragma once 
#include "./cluster.hpp"

class lut{
public:
    int index;
    double time ;
    double freq;
    double aoa;
    double pw;
};

int ispresentt(clusterPw & pw, std::vector<lut> & lastValues);
void updater(clusterPw & pw, std::vector<lut> & lastValues,std::ofstream & emitters);