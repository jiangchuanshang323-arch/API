#include "ArxModel.h"
#include <stdexcept>
#include <iostream>
#include <nlohmann/json.hpp>
#include <iomanip>
#include "API.h"

ArxModel::ArxModel(const std::vector<double>& a, const std::vector<double>& b, int delayOrder, double stdDeviation)
     {
   
    setACoefficients(a);
    setBCoefficients(b);
    setDelayOrder(delayOrder);
    setStandardDeviation(stdDeviation);
}
/********************************************/
void ArxModel::setParameters(const std::vector<double>& a, const std::vector<double>& b, int delayOrder, double stdDeviation) {
	setACoefficients(a);
	setBCoefficients(b);
	setDelayOrder(delayOrder);
	setStandardDeviation(stdDeviation);

}

void ArxModel::clearBuffers() {
	inputDeque.clear();
	outputDeque.clear();
	delayDeque.clear();
}
std::vector<double> ArxModel::getACoefficients() const {
	return a_coeff;
}

std::vector<double> ArxModel::getBCoefficients() const {
	return b_coeff;
}

int ArxModel::getDelayOrder() const {
	return delayOrder;
}

double ArxModel::getStandardDeviation() const {
	return stdDeviation;
}
/********************************************/// Constructor to load from file
ArxModel::ArxModel(const std::string& filename) {
    loadFromFile(filename); 
}

ArxModel::~ArxModel() {

}

void ArxModel::setACoefficients(const std::vector<double>& a) {
    if (!a.empty() && a[0] == 1.0) {
        a_coeff.assign(a.begin() + 1, a.end());
    }
    else {
        a_coeff = a;
    }

    outputDeque.clear();
    for (size_t i = 0; i < a_coeff.size(); ++i) {
        outputDeque.push_back(0.0);
    }
}

void ArxModel::setBCoefficients(const std::vector<double>& b) {
    b_coeff = b;

    inputDeque.clear();
    for (size_t i = 0; i < b_coeff.size(); ++i) {
        inputDeque.push_back(0.0);
    }
}

void ArxModel::setDelayOrder(int delayOrder) {
    this->delayOrder = (delayOrder > 0) ? delayOrder : 1;

    delayDeque.clear();
    for (int i = 0; i < this->delayOrder; ++i) {
        delayDeque.push_back(0.0);
    }
}

void ArxModel::setStandardDeviation(double stdDeviation) {
    if (stdDeviation <= 0.0) {
        this->stdDeviation = 0.0;
    }
    else {
        this->stdDeviation = stdDeviation;
		disturbance = std::normal_distribution<double>(0.0, this->stdDeviation);
    }

    
}
double ArxModel::simulateDisturbance() {
	if (stdDeviation > 0.0) {
		return disturbance(generator);
	}
	else {
		return 0.0;
	}
	
}
// Serialize the object to JSON
nlohmann::json ArxModel::toJSON() const {
    nlohmann::json j;

    j["a_coeff"] = a_coeff;
    j["b_coeff"] = b_coeff;
    j["delayOrder"] = delayOrder;
    j["stdDeviation"] = stdDeviation;
    return j;
}
// Save the object to a file
void ArxModel::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (file.is_open()) {
        file << toJSON().dump(4); // Pretty print with 4 spaces
        file.close();
    }
    else {
        throw std::runtime_error("Unable to open file for writing");
    }
}

// Deserialize the object from JSON
void ArxModel::fromJSON(const nlohmann::json& j) {
    setACoefficients( j.at("a_coeff").get<std::vector<double>>() );
    setBCoefficients( j.at("b_coeff").get<std::vector<double>>());
    setDelayOrder(  j.at("delayOrder").get<int>());
    setStandardDeviation( j.at("stdDeviation").get<double>());
}

// Load the object from a file
void ArxModel::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (file.is_open()) {
        nlohmann::json j;
        file >> j;
        fromJSON(j);
        file.close();
    }
    else {
        throw std::runtime_error("Unable to open file for reading");
    }
}

// Comparison operator
bool ArxModel::operator==(const ArxModel& other) const {
    return a_coeff == other.a_coeff &&
        b_coeff == other.b_coeff &&
        delayOrder == other.delayOrder &&
        stdDeviation == other.stdDeviation;
}

double ArxModel::simulate(double u_i) {
    delayDeque.push_back(u_i);
    double delayedInput = 0.0;
    if (delayDeque.size() > delayOrder) {
        delayedInput = delayDeque.front();
        delayDeque.pop_front();
    }

    inputDeque.push_back(delayedInput);
    if (inputDeque.size() > b_coeff.size()) {
        inputDeque.pop_front();
    }

    double numerator = std::inner_product(b_coeff.begin(), b_coeff.end(), inputDeque.rbegin(), 0.0);
    double denominator = std::inner_product(a_coeff.begin(), a_coeff.end(), outputDeque.rbegin(), 0.0);

    double e_i = simulateDisturbance();
    double y_i = numerator - denominator + e_i;

    outputDeque.push_back(y_i);
    if (outputDeque.size() > a_coeff.size()) {
        outputDeque.pop_front();
    }

    return y_i;
}

// Simulate the disturbance (this function is kept for completeness, assuming implementation elsewhere)



void reportErrorInSequence(std::vector<double>& expected, std::vector<double>& actual)
{
	constexpr size_t PREC = 3;
	std::cerr << std::fixed << std::setprecision(PREC);
	std::cerr << "  Expected:\t";
	for (auto& el : expected)
		std::cerr << el << ", ";
	std::cerr << "\n  Actual:\t";
	for (auto& el : actual)
		std::cerr << el << ", ";
	std::cerr << std::endl << std::endl;
}

bool compareSequences(std::vector<double>& expected, std::vector<double>& actual)
{
	constexpr double TOL = 1e-3;	// tolerance for comparison of floating point values
	bool result = actual.size() == expected.size();
	for (int i = 0; result && i < actual.size(); i++)
		result = fabs(actual[i] - expected[i]) < TOL;
	return result;
}

void test_ArxModel_noExcitation()
{
	// Signature of the test:
	std::cerr << "ArxModel (-0.4 | 0.6 | 1 | 0 ) -> zero excitation test: ";
	try
	{
		// Data preparation:
		ArxModel testInstance({ -0.4 }, { 0.6 }, 1, 0);
		constexpr size_t ITER_COUNT = 30;
		std::vector<double> signalIn(ITER_COUNT);          // model excitation (here: all zeroes)
		std::vector<double> expectedSignalOut(ITER_COUNT); // expected output sequence (here: all zeroes)
		std::vector<double> actualSignalOut(ITER_COUNT);   // actual output sequence

		// Model simulation:
		for (int i = 0; i < ITER_COUNT; i++)
			actualSignalOut[i] = testInstance.simulate(signalIn[i]);

		// Validation of correctness, reporting of test result:
		if (compareSequences(expectedSignalOut, actualSignalOut))
			std::cerr << "OK!\n";
		else
		{
			std::cerr << "FAIL!\n";
			reportErrorInSequence(expectedSignalOut, actualSignalOut);
		}
	}
	catch (...)
	{
		std::cerr << "INTERRUPTED! (unexpected exception)\n";
	}
}

void test_ArxModel_unitStep_v1()
{
	// Signature of the test:
	std::cerr << "ArxModel (-0.4 | 0.6 | 1 | 0 ) -> step response test, version 1: ";

	try
	{
		// Data preparation:
		ArxModel testInstance({ -0.4 }, { 0.6 }, 1, 0);
		constexpr size_t ITER_COUNT = 30;
		std::vector<double> signalIn(ITER_COUNT);          // model excitation
		std::vector<double> expectedSignalOut(ITER_COUNT); // expected output sequence
		std::vector<double> actualSignalOut(ITER_COUNT);   // actual output sequence

		// Simulation of a unit step signal at time 1 (!!i is a double negation of i and it gives 1 for i != 0):
		for (int i = 0; i < ITER_COUNT; i++)
			signalIn[i] = !!i;

		expectedSignalOut = { 0, 0, 0.6, 0.84, 0.936, 0.9744, 0.98976, 0.995904, 0.998362, 0.999345, 0.999738, 0.999895, 0.999958, 0.999983, 0.999993, 0.999997, 0.999999, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };

		// Model simulation:
		for (int i = 0; i < ITER_COUNT; i++)
			actualSignalOut[i] = testInstance.simulate(signalIn[i]);

		// Validation of correctness, reporting of test result:
		if (compareSequences(expectedSignalOut, actualSignalOut))
			std::cerr << "OK!\n";
		else
		{
			std::cerr << "FAIL!\n";
			reportErrorInSequence(expectedSignalOut, actualSignalOut);
		}
	}
	catch (...)
	{
		std::cerr << "INTERRUPTED! (unexpected exception)\n";
	}
}

void test_ArxModel_unitStep_v2()
{
	// Signature of the test:
	std::cerr << "ArxModel (-0.4 | 0.6 | 2 | 0 ) -> step response test, version 2: ";

	try
	{
		// Data preparation:
		ArxModel testInstance({ -0.4 }, { 0.6 }, 2, 0);
		constexpr size_t ITER_COUNT = 30;
		std::vector<double> signalIn(ITER_COUNT);          // model excitation
		std::vector<double> expectedSignalOut(ITER_COUNT); // expected output sequence
		std::vector<double> actualSignalOut(ITER_COUNT);   // actual output sequence

		// Simulation of a unit step signal at time 1 (!!i is a double negation of i and it gives 1 for i != 0):
		for (int i = 0; i < ITER_COUNT; i++)
			signalIn[i] = !!i;

		expectedSignalOut = { 0, 0, 0, 0.6, 0.84, 0.936, 0.9744, 0.98976, 0.995904, 0.998362, 0.999345, 0.999738, 0.999895, 0.999958, 0.999983, 0.999993, 0.999997, 0.999999, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };

		// Model simulation:
		for (int i = 0; i < ITER_COUNT; i++)
			actualSignalOut[i] = testInstance.simulate(signalIn[i]);

		// Validation of correctness, reporting of test result:
		if (compareSequences(expectedSignalOut, actualSignalOut))
			std::cerr << "OK!\n";
		else
		{
			std::cerr << "FAIL!\n";
			reportErrorInSequence(expectedSignalOut, actualSignalOut);
		}
	}
	catch (...)
	{
		std::cerr << "INTERRUPTED! (unexpected exception)\n";
	}
}

void test_ArxModel_unitStep_v3()
{
	// Signature of the test:
	std::cerr << "ArxModel (-0.4, 0.2 | 0.6, 0.3 | 2 | 0 ) -> step response test, version 3: ";
	try
	{
		// Data preparation:
		ArxModel testInstance({ -0.4,0.2 }, { 0.6, 0.3 }, 2, 0);
		constexpr size_t ITER_COUNT = 30;
		std::vector<double> signalIn(ITER_COUNT);          // model excitation
		std::vector<double> expectedSignalOut(ITER_COUNT); // expected output sequence
		std::vector<double> actualSignalOut(ITER_COUNT);   // actual output sequence

		// Simulation of a unit step signal at time 1 (!!i is a double negation of i and it gives 1 for i != 0):
		for (int i = 0; i < ITER_COUNT; i++)
			signalIn[i] = !!i;

		expectedSignalOut = { 0, 0, 0, 0.6, 1.14, 1.236, 1.1664, 1.11936, 1.11446, 1.12191, 1.12587, 1.12597, 1.12521, 1.12489, 1.12491, 1.12499, 1.12501, 1.12501, 1.125, 1.125, 1.125, 1.125, 1.125, 1.125, 1.125, 1.125, 1.125, 1.125, 1.125, 1.125 };

		// Model simulation:
		for (int i = 0; i < ITER_COUNT; i++)
			actualSignalOut[i] = testInstance.simulate(signalIn[i]);

		// Validation of correctness, reporting of test result:
		if (compareSequences(expectedSignalOut, actualSignalOut))
			std::cerr << "OK!\n";
		else
		{
			std::cerr << "FAIL!\n";
			reportErrorInSequence(expectedSignalOut, actualSignalOut);
		}
	}
	catch (...)
	{
		std::cerr << "INTERRUPTED! (unexpected exception)\n";
	}
}

