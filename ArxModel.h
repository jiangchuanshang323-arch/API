#pragma once

#include "SisoObject.h"
#include <vector>
#include <deque>
#include <random>
#include <fstream>
#include <nlohmann/json.hpp> 
#include <iomanip>
class ArxModel : public SisoObject {
public:
    ArxModel(const std::vector<double>& a, const std::vector<double>& b, int delayOrder = 1.0, double stdDeviation = 0.0);
    ArxModel(const std::string& filename);
    ArxModel() = delete;
    virtual ~ArxModel();

    // Correct function names to match the ones used in the header file
    void setACoefficients(const std::vector<double>& a);
    void setBCoefficients(const std::vector<double>& b);
    void setDelayOrder(int delayOrder);
    void setStandardDeviation(double stdDeviation);

    std::vector<double> getACoefficients() const;
    std::vector<double> getBCoefficients() const;
    int getDelayOrder() const;
    double getStandardDeviation() const;

    nlohmann::json toJSON() const;
    void saveToFile(const std::string& filename) const;
    void fromJSON(const nlohmann::json& j);
    void loadFromFile(const std::string& filename);

    bool operator==(const ArxModel& other) const;

    // Function to simulate with input parameter
    virtual double simulate(double u_i);

    // Static utility functions
    static void reportErrorInSequence(std::vector<double>& expected, std::vector<double>& actual);
    static bool compareSequences(std::vector<double>& expected, std::vector<double>& actual);
    static void test_ArxModel_noExcitation();
    static void test_ArxModel_unitStep_v1();
    static void test_ArxModel_unitStep_v2();
    static void test_ArxModel_unitStep_v3();

    // New setter function
    void setParameters(const std::vector<double>& a, const std::vector<double>& b, int delayOrder, double stdDeviation);
    void clearBuffers();

private:
    std::vector<double> a_coeff;
    std::vector<double> b_coeff;
    int delayOrder;
    double stdDeviation;

    std::default_random_engine generator;
    std::normal_distribution<double> disturbance;

    std::deque<double> inputDeque;
    std::deque<double> outputDeque;
    std::deque<double> delayDeque;

    double simulateDisturbance();
};


