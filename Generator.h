//#pragma once
//
//#include <memory>
//#include <random>
//#include <cmath>
//#include <string>
//#include <stdexcept>  // For std::invalid_argument
//#include <iostream>
//class Generator {
//public:
//    virtual double simulate() = 0;
//    virtual ~Generator() = default;
//    virtual std::string getDescription() const = 0;
//};
//
//class GeneratorBase : public Generator {
//private:
//    double value;
//
//public:
//    GeneratorBase(double initialValue = 0.0) : value(initialValue) {}
//    double simulate() override { return value; }
//
//    void setValue(double newValue) { value = newValue; }
//    std::string getDescription() const override {
//        return "Constant: " + std::to_string(value);
//    }
//};
//
//class GeneratorDecor : public Generator {
//protected:
//    std::unique_ptr<Generator> m_base;
//
//public:
//    GeneratorDecor(std::unique_ptr<Generator> base) : m_base(std::move(base)) {}
//    double simulate() override { return m_base->simulate(); }
//    std::string getDescription() const override {
//        return m_base->getDescription();
//    }
//};
//
//class GeneratorNoise : public GeneratorDecor {
//private:
//    std::normal_distribution<double> dist;
//    std::mt19937 rng;
//
//public:
//    GeneratorNoise(std::unique_ptr<Generator> base, double stddev = 1.0)
//        : GeneratorDecor(std::move(base)), rng(std::random_device{}()) {
//        if (stddev <= 0) {
//            throw std::invalid_argument("Standard deviation must be greater than 0.");
//        }
//        dist = std::normal_distribution<double>(0.0, stddev);
//    }
//
//    double simulate() override { return m_base->simulate() + dist(rng); }
//    std::string getDescription() const override {
//        return m_base->getDescription() + " + Noise(stddev=" + std::to_string(dist.stddev()) + ")";
//    }
//};
//#ifndef M_PI
//#define M_PI 3.14159265358979323846
//#endif
//
//#include <iostream>
//#include <stdexcept>
//
//class GeneratorSine : public GeneratorDecor {
//private:
//    double amplitude;       // 信号幅度
//    double omega;           // 角频率
//    double sin_omega, cos_omega;  // 正弦和余弦常量
//    double sprev, cprev;    // 前一时刻的正弦和余弦值
//    double period;          // 周期 (以样本为单位)
//
//public:
//    GeneratorSine(std::unique_ptr<Generator> base, double amplitude, double period)
//        : GeneratorDecor(std::move(base)), amplitude(amplitude), period(period), sprev(0), cprev(1) {
//        if (period <= 0) {
//            throw std::invalid_argument("Period must be greater than zero.");
//        }
//        omega = 2 * M_PI / period;  // 根据周期计算角频率
//        sin_omega = std::sin(omega);  // 预计算正弦和余弦值
//        cos_omega = std::cos(omega);
//    }
//
//    // 设置幅度
//    void setAmplitude(double newAmplitude) {
//        if (newAmplitude <= 0) {
//            throw std::invalid_argument("Amplitude must be greater than zero.");
//        }
//        amplitude = newAmplitude;
//    }
//
//    // 设置周期
//    void setPeriod(double newPeriod) {
//        if (newPeriod <= 0) {
//            throw std::invalid_argument("Period must be greater than zero.");
//        }
//        period = newPeriod;
//        omega = 2 * M_PI / period;  // 更新角频率
//        sin_omega = std::sin(omega);  // 重新计算正弦和余弦
//        cos_omega = std::cos(omega);
//    }
//
//    
//    double simulate() override {
//        double s = cprev * sin_omega + sprev * cos_omega;  
//        double c = cprev * cos_omega - sprev * sin_omega;  
//        sprev = s;  
//        cprev = c;  
//
//        double result = amplitude * s + m_base->simulate();  
//        std::cout << "Sine Signal: " << result << std::endl;  
//        return result;
//    }
//
//    std::string getDescription() const override {
//        return m_base->getDescription() + " + Sine(amplitude=" + std::to_string(amplitude) + ", period=" + std::to_string(period) + ")";
//    }
//};
//
//
//#include <iostream>
//#include <stdexcept>
//
//class GeneratorSquare : public GeneratorDecor {
//private:
//    double amplitude;       // 信号幅度
//    int duration;           // 一个周期的持续时间（样本数）
//    int counter;            // 计数器，用于切换方波的状态
//
//public:
//    // 构造函数，初始化幅度、周期持续时间等
//    GeneratorSquare(std::unique_ptr<Generator> base, double amplitude, int duration)
//        : GeneratorDecor(std::move(base)), amplitude(amplitude), duration(duration), counter(0) {
//        if (amplitude <= 0) {
//            throw std::invalid_argument("Amplitude must be greater than zero.");
//        }
//        if (duration <= 0) {
//            throw std::invalid_argument("Duration must be greater than zero.");
//        }
//    }
//
//    // 设置幅度
//    void setAmplitude(double newAmplitude) {
//        if (newAmplitude <= 0) {
//            throw std::invalid_argument("Amplitude must be greater than zero.");
//        }
//        amplitude = newAmplitude;
//    }
//
//    // 设置周期持续时间
//    void setDuration(int newDuration) {
//        if (newDuration <= 0) {
//            throw std::invalid_argument("Duration must be greater than zero.");
//        }
//        duration = newDuration;
//        counter = 0;  // 重新开始计数
//    }
//
//    // 生成方波信号
//    double simulate() override {
//        double value = (counter < duration / 2) ? amplitude : 0;  // 生成方波
//        counter = (counter + 1) % duration;  // 重置计数器
//
//        double result = value + m_base->simulate();  // 返回方波信号
//        std::cout << "Square Signal: " << result << std::endl;  // 调试输出
//        return result;
//    }
//
//    // 获取描述信息
//    std::string getDescription() const override {
//        return m_base->getDescription() + " + Square(amplitude=" + std::to_string(amplitude) +
//            ", duration=" + std::to_string(duration) + ")";
//    }
//};

#pragma once

#include <memory>
#include <random>
#include <cmath>
#include <string>
#include <stdexcept>  // For std::invalid_argument
#include <iostream>

// 抽象类：信号生成器
class Generator {
public:
    virtual double simulate() = 0;
    virtual ~Generator() = default;
    virtual std::string getDescription() const = 0;
};

// 基础类：恒定值生成器
class GeneratorBase : public Generator {
private:
    double value;

public:
    GeneratorBase(double initialValue = 0.0) : value(initialValue) {}
    double simulate() override { return value; }

    void setValue(double newValue) { value = newValue; }
    std::string getDescription() const override {
        return "Constant: " + std::to_string(value);
    }
};

// 装饰器基类
class GeneratorDecor : public Generator {
protected:
    std::shared_ptr<Generator> m_base;

public:
    GeneratorDecor(std::shared_ptr<Generator> base) : m_base(std::move(base)) {}
    double simulate() override { return m_base->simulate(); }
    std::string getDescription() const override { return m_base->getDescription(); }
};
// M_PI 常量定义
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

class GeneratorSine : public GeneratorDecor {
private:
    double amplitude;
    double period;
    double angleIncrement;
    double currentAngle;

public:
    GeneratorSine(std::shared_ptr<Generator> base, double ampl, int per)
        : GeneratorDecor(std::move(base)), amplitude(ampl), period(per), currentAngle(0.0) {
        angleIncrement = 2.0 * M_PI / period;
    }

    double simulate() override {
        double value = amplitude * sin(currentAngle);
        currentAngle += angleIncrement;
        if (currentAngle > 2.0 * M_PI) currentAngle -= 2.0 * M_PI;
        return value + m_base->simulate();
    }
};


// 装饰器：方波生成器
class GeneratorSquare : public GeneratorDecor {
private:
    double amplitude;
    int samplesHi;
    int samplesLo;
    int counter;

public:
    GeneratorSquare(std::shared_ptr<Generator> base, double ampl, int hi, int lo)
        : GeneratorDecor(std::move(base)), amplitude(ampl), samplesHi(hi), samplesLo(lo), counter(0) {}

    double simulate() override {
        double value = (counter < samplesHi) ? amplitude : -amplitude;
        counter = (counter + 1) % (samplesHi + samplesLo);
        return value + m_base->simulate();
    }
        };
class GeneratorNoise : public GeneratorDecor {
private:
    std::normal_distribution<double> dist;
    std::mt19937 rng;

public:
    GeneratorNoise(std::shared_ptr<Generator> base, double stddev = 1.0)
        : GeneratorDecor(std::move(base)), rng(std::random_device{}()) {
        dist = std::normal_distribution<double>(0.0, stddev);
    }

    double simulate() override { return m_base->simulate() + dist(rng); }
};



