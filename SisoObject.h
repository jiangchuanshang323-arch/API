#pragma once
#include <vector>
#include <iostream>

class SisoObject {
public:
    
    virtual double simulate(double u) = 0;

    
    virtual ~SisoObject() {}

protected:
    
    static bool compareSequences(const std::vector<double>& expected, const std::vector<double>& actual);
    static void reportErrorInSequence(const std::vector<double>& expected, const std::vector<double>& actual);
};


 
