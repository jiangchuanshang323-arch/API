#pragma once

#include <windows.h>
#include <memory>
#include <string>
#include "ArxModel.h"
#include "Generator.h"
#include "PID.h"

class SimulationUI {
public:
    SimulationUI();
    void InitializeUI(HWND hWnd);
    void StartSimulation();
    void StopSimulation();
    void SaveConfiguration();
    void LoadConfiguration();
    void DrawPlot(HDC hdc);
    void OnTimer();

    std::shared_ptr<Generator> waveGenerator;
    std::shared_ptr<Generator> baseGenerator;
    std::shared_ptr<PidController> pidController;

private:
    HWND hWndMain;
    HWND hButtonStart;
    HWND hButtonStop;
    HWND hButtonSave;
    HWND hButtonLoad;
    HWND hEditPIDK;
    HWND hEditPIDTI;
    HWND hEditPIDTD;
    HWND hEditCoeffA;
    HWND hEditCoeffB;
    HWND hEditDelay;
    HWND hEditStdDev;
    HWND hButtonSquareWave;
    HWND hButtonSineWave;
    HWND hButtonNoise;
    HWND hSimPeriod;
    UINT_PTR timerID;
    int simulationStep;
    int dataCount;
    double coeffA;
    double coeffB;
    int delay;
    double stdDev;
    double referenceData[360];
    double simulationData[360];
    double errorData[360];

    ArxModel arxModel;
};
