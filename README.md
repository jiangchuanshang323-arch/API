<div align="center">

# 📈 API — PID & ARX Closed-Loop Control Simulator (C++ / Win32)
# 基于 C++ 与 Win32 API 的 PID 与 ARX 闭环控制系统仿真器

[![C++](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Platform](https://img.shields.io/badge/Platform-Windows%20Win32%20API-0078D6?style=flat-square&logo=windows&logoColor=white)](#)
[![IDE](https://img.shields.io/badge/IDE-Visual%20Studio-5C2D91?style=flat-square&logo=visualstudio&logoColor=white)](#)

[English](#english) · [中文说明](#中文说明)

</div>

---

## <a id="english"></a>📖 English

### Overview
**API** is a Windows desktop **closed-loop control system simulator** written in **C++** using the native **Win32 API**. It provides a graphical user interface (`PID Simulation GUI`) to configure a discrete **PID controller**, an **ARX (AutoRegressive with eXogenous input) plant model**, and composite **reference signal generators**, visualizing the reference trajectory, system output, and control error in real time.

### ✨ Key Features
- **Modular Object-Oriented Architecture**:
  - `SisoObject`: Base interface for Single-Input Single-Output dynamic blocks.
  - `PidController` (`PID.h/.cpp`): Discrete PID controller with tunable proportional gain ($K$), integral time ($T_i$), and derivative time ($T_d$).
  - `ArxModel` (`ArxModel.h/.cpp`): Configurable ARX discrete-time plant with coefficients $A$, $B$, transport delay, and Gaussian noise standard deviation.
  - `ConnectedSystem` & `Feedback` (`ConnectedSystem.h/.cpp`, `Feedback.h/.cpp`): Composes series and closed-loop feedback interconnections.
- **Decorator-Based Signal Generators** (`Generator.h/.cpp`):
  - Supports composing `GeneratorSquare` (square wave), `GeneratorSine` (sine wave), and `GeneratorNoise` (stochastic noise) on top of a base setpoint generator.
- **Native Win32 GUI & Config Persistence**:
  - Real-time GDI waveform plotting (`DrawPlot`) driven by `WM_TIMER`.
  - JSON configuration save/load support via integrated `nlohmann/json` (`json.hpp`).

### 📂 Repository Structure
```text
API/
├── API.sln / API.vcxproj          # Visual Studio solution & project
├── Main.cpp                       # Win32 window procedure & message loop
├── API.h                          # SimulationUI class & GUI controls
├── SisoObject.h / .cpp            # SISO block base abstraction
├── PID.h / .cpp                   # Discrete PID controller
├── ArxModel.h / .cpp              # ARX plant model
├── Generator.h / .cpp             # Square, Sine, and Noise signal generators
├── ConnectedSystem.h / .cpp       # Block interconnection
├── Feedback.h / .cpp              # Closed-loop feedback block
├── Gain.h / .cpp                  # Gain block
├── json.hpp                       # JSON serialization header
└── unittest.cpp                   # Unit tests for signal generators & blocks
```

### 🔧 Build & Run
1. Open `API.sln` in **Visual Studio** (Windows Desktop C++ workload).
2. Select `Debug` or `Release` (`x64` / `Win32`) and build (`Ctrl+Shift+B`).
3. Run the application (`F5`) to launch **PID Simulation GUI**, tune parameters, select input waveforms, and start real-time simulation.

---

## <a id="中文说明"></a>📖 中文说明

### 项目简介
**API** 是一个基于 **C++** 和原生 **Windows Win32 API** 开发的**闭环控制系统桌面仿真器（PID Simulation GUI）**。程序采用面向对象模块化设计，内置离散 **PID 控制器**、**ARX 被控对象模型**以及可叠加的**信号发生器**，支持通过界面实时调节参数并绘制设定值、系统输出与误差曲线。

### ✨ 核心特性
- **面向对象控制模块设计**：
  - `SisoObject`：单输入单输出（SISO）系统模块基类。
  - `PidController`：支持比例系数 $K$、积分时间 $T_i$、微分时间 $T_d$ 在线调节的离散 PID 控制器。
  - `ArxModel`：支持自定义多项式系数 $A$、$B$、纯滞后步数（Delay）与噪声标准差的离散 ARX 对象模型。
  - `ConnectedSystem` / `Feedback` / `Gain`：支持系统串联与闭环负反馈连接。
- **可组合信号发生器**：支持在基准信号上叠加方波（`GeneratorSquare`）、正弦波（`GeneratorSine`）与随机噪声（`GeneratorNoise`）。
- **实时绘图与配置保存**：通过 Win32 `WM_TIMER` 与 GDI 实时绘制 360 步仿真波形，并集成 `json.hpp` 支持仿真参数的保存与加载。
