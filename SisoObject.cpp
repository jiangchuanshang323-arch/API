#include "SisoObject.h"
#include <cmath>
#include <iostream>

bool SisoObject::compareSequences(const std::vector<double>& expected, const std::vector<double>& actual) {
    const double TOLERANCE = 1e-4;
    if (expected.size() != actual.size()) return false;
    for (size_t i = 0; i < expected.size(); ++i) {
        if (std::fabs(expected[i] - actual[i]) > TOLERANCE) return false;
    }
    return true;
}


void SisoObject::reportErrorInSequence(const std::vector<double>& expected, const std::vector<double>& actual) {
    std::cerr << "Expected: ";
    for (double val : expected) std::cerr << val << " ";
    std::cerr << "\nActual: ";
    for (double val : actual) std::cerr << val << " ";
    std::cerr << std::endl;
    
}
