#pragma once

#include "SisoObject.h"
#include <vector>
#include <string>
#include <sstream>
#include <iostream>
#include <nlohmann/json.hpp> 

class PidController : public SisoObject {
private:
    double k;                 // Proportional gain
    double TI;                // Integral time
    double TD;                // Derivative time
    double integralMemory;    // Accumulated integral
    double previousError;     // Previous error
    double samplingTime = 0.0; // Sampling time
    bool isFirstStep = true;  // Flag for first step in simulation

    double calculateProportional(double error) const;
    double calculateIntegral(double error);
    double calculateDerivative(double error);

public:
    // Constructors
    PidController(double k = 0.0, double TI = 0.0, double TD = 0.0);
    PidController(const nlohmann::json& j);

    // Setters
    void setK(double k);
    void setTI(double TI);
    void setTD(double TD);

    // Serialization
    nlohmann::json toJson() const;

    // Override simulate
    double simulate(double error) override;

    // Test functions
    static void test_P_noExcitation();
    static void test_P_unitStep();
    static void test_PI_unitStep_v1();
    static void test_PI_unitStep_v2();
    static void test_PID_unitStep();
    static void testSerialization();
};

