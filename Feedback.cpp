#include "Feedback.h"

// Constructor
FeedbackLoop::FeedbackLoop(std::shared_ptr<ArxModel> plant, std::shared_ptr<PidController> controller, double initialOutput)
    : plant(std::move(plant)), controller(std::move(controller)), previousOutput(initialOutput), currentError(0.0), controlSignal(0.0) {}

// Simulate method
double FeedbackLoop::simulate(double setpoint) {
    // Calculate error
    currentError = setpoint - previousOutput;

    // Generate control signal from controller
    controlSignal = controller->simulate(currentError);

    // Simulate plant with control signal
    previousOutput = plant->simulate(controlSignal);

    return previousOutput;
}
void FeedbackLoop::setPreviousOutput(double initialOutput) {
    previousOutput = initialOutput;
}

std::shared_ptr<PidController> FeedbackLoop::getController() const {
    return controller;
}
// Serialization
nlohmann::json FeedbackLoop::toJson() const {
    return {
        {"plant", plant->toJSON()},
        {"controller", controller->toJson()},
        {"previousOutput", previousOutput}
    };
}

// Deserialize
FeedbackLoop::FeedbackLoop(const nlohmann::json& j) {
    if (j.contains("plant")) {
        plant = std::make_shared<ArxModel>(j.at("plant"));
    }

    if (j.contains("controller")) {
        controller = std::make_shared<PidController>(j.at("controller"));
    }

    previousOutput = j.value("previousOutput", 0.0);
}

// Getters
double FeedbackLoop::getError() const {
    return currentError;
}

double FeedbackLoop::getControlSignal() const {
    return controlSignal;
}


