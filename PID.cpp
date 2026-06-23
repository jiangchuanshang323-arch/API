#include "PID.h"

// Constructor
PidController::PidController(double k, double TI, double TD) : integralMemory(0.0), previousError(0.0) {
    setK(k);
    setTI(TI);
    setTD(TD);
}

// Setters
void PidController::setK(double k) {
    this->k = k;
}

void PidController::setTI(double TI) {
    this->TI = (TI < 0.0) ? 0.0 : TI;
}

void PidController::setTD(double TD) {
    this->TD = (TD < 0.0) ? 0.0 : TD;
}

// Proportional Component
double PidController::calculateProportional(double error) const {
    return k * error;
}

// Integral Component
double PidController::calculateIntegral(double error) {
    if (TI > 0.0) {
        integralMemory += error;
        return (1.0 / TI) * integralMemory;
    }
    return 0.0;
}

// Derivative Component
double PidController::calculateDerivative(double error) {
    if (TD > 0.0) {
        double derivative = TD * (error - previousError);
        previousError = error;
        return derivative;
    }
    return 0.0;
}

// Simulate Method
double PidController::simulate(double error) {
    double output = 0.0;
    output += calculateProportional(error);
    output += calculateIntegral(error);
    output += calculateDerivative(error);
    return output;
}


// se/dese
nlohmann::json PidController::toJson() const {
	return {
		{"k", k},
		{"TI", TI},
		{"TD", TD},
		{"integralMemory", integralMemory},
		{"previousError", previousError},
		{"samplingTime", samplingTime}
	};
}
PidController::PidController(const nlohmann::json& j)
	: k(j.at("k").get<double>()),
	TI(j.at("TI").get<double>()),
	TD(j.at("TD").get<double>()),
	integralMemory(j.at("integralMemory").get<double>()),
	previousError(j.at("previousError").get<double>()),
	samplingTime(j.at("samplingTime").get<double>()),
	isFirstStep(true) 
{
}



 
