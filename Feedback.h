#pragma once

#include "SisoObject.h"
#include "ArxModel.h"
#include "PID.h"
#include <nlohmann/json.hpp> 
#include <memory>
#include <iostream>
#include <vector>

class FeedbackLoop : public SisoObject {
private:
    std::shared_ptr<ArxModel> plant;
    std::shared_ptr<PidController> controller;
    double previousOutput;
    double currentError;
    double controlSignal;

public:
    // 构造函数
    FeedbackLoop(std::shared_ptr<ArxModel> plant, std::shared_ptr<PidController> controller, double initialOutput = 0.0);
    FeedbackLoop(const nlohmann::json& j);

    // 模拟方法
    double simulate(double setpoint) override;
    void setPreviousOutput(double initialOutput);
    // 序列化
    nlohmann::json toJson() const;

    // Getter 方法
    double getError() const;
    double getControlSignal() const;
    std::shared_ptr<PidController> getController() const; // 新增的 getter 方法
};
