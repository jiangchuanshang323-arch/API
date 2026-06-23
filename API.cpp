#include "API.h"
#include <string>
#include <random>
#include <commdlg.h>
#include <fstream>
#include <iostream>

#include <algorithm>

SimulationUI::SimulationUI()
    : hWndMain(NULL), timerID(0), simulationStep(0), dataCount(0),
    coeffA(1.0), coeffB(0.5), delay(1), stdDev(0.1),
    arxModel({ 1.0 }, { 0.5 }, 1, 0.1) {
    memset(referenceData, 0, sizeof(referenceData));
    memset(simulationData, 0, sizeof(simulationData));
    memset(errorData, 0, sizeof(errorData));

    // 初始化生成器
    baseGenerator = std::make_shared<GeneratorBase>(0.0);
    waveGenerator = baseGenerator; // 默认无波形叠加
}

void SimulationUI::InitializeUI(HWND hWnd) {
    hWndMain = hWnd;

    // 调整窗口大小
    MoveWindow(hWnd, 100, 100, 1000, 900, TRUE);

    // 绘图区域在顶部
    RECT clientRect;
    GetClientRect(hWnd, &clientRect);
    int plotHeight = (clientRect.bottom / 2) - 50;

    // 第一行：波形选择按钮
    CreateWindow(L"STATIC", L"Generator:", WS_CHILD | WS_VISIBLE, 10, plotHeight + 50, 70, 25, hWnd, NULL, NULL, NULL);
    hButtonSquareWave = CreateWindow(L"BUTTON", L"Square", WS_CHILD | WS_VISIBLE, 180, plotHeight + 50, 80, 30, hWnd, (HMENU)2001, NULL, NULL);
    hButtonSineWave = CreateWindow(L"BUTTON", L"Sine", WS_CHILD | WS_VISIBLE, 360, plotHeight + 50, 80, 30, hWnd, (HMENU)2002, NULL, NULL);
    hButtonNoise = CreateWindow(L"BUTTON", L"Noise", WS_CHILD | WS_VISIBLE, 540, plotHeight + 50, 80, 30, hWnd, (HMENU)2003, NULL, NULL);

    // 第二行：开始、停止、保存、加载按钮
    hButtonStart = CreateWindow(L"BUTTON", L"Start", WS_CHILD | WS_VISIBLE, 10, plotHeight + 10, 100, 30, hWnd, (HMENU)1001, NULL, NULL);
    hButtonStop = CreateWindow(L"BUTTON", L"Stop", WS_CHILD | WS_VISIBLE, 120, plotHeight + 10, 100, 30, hWnd, (HMENU)1002, NULL, NULL);
    hButtonSave = CreateWindow(L"BUTTON", L"Save", WS_CHILD | WS_VISIBLE, 230, plotHeight + 10, 100, 30, hWnd, (HMENU)1003, NULL, NULL);
    hButtonLoad = CreateWindow(L"BUTTON", L"Load", WS_CHILD | WS_VISIBLE, 340, plotHeight + 10, 100, 30, hWnd, (HMENU)1004, NULL, NULL);

    // 第三行：PID 参数输入框
    CreateWindow(L"STATIC", L"K:", WS_CHILD | WS_VISIBLE, 10, plotHeight + 90, 20, 25, hWnd, NULL, NULL, NULL);
    hEditPIDK = CreateWindow(L"EDIT", L"0.5", WS_CHILD | WS_VISIBLE | WS_BORDER, 40, plotHeight + 90, 50, 25, hWnd, NULL, NULL, NULL);

    CreateWindow(L"STATIC", L"TI:", WS_CHILD | WS_VISIBLE, 190, plotHeight + 90, 20, 25, hWnd, NULL, NULL, NULL);
    hEditPIDTI = CreateWindow(L"EDIT", L"2000.0", WS_CHILD | WS_VISIBLE | WS_BORDER, 220, plotHeight + 90, 50, 25, hWnd, NULL, NULL, NULL);

    CreateWindow(L"STATIC", L"TD:", WS_CHILD | WS_VISIBLE, 370, plotHeight + 90, 20, 25, hWnd, NULL, NULL, NULL);
    hEditPIDTD = CreateWindow(L"EDIT", L"0.1", WS_CHILD | WS_VISIBLE | WS_BORDER, 400, plotHeight + 90, 50, 25, hWnd, NULL, NULL, NULL);

    // 第四行：ARX 模型参数输入框
    CreateWindow(L"STATIC", L"A:", WS_CHILD | WS_VISIBLE, 10, plotHeight + 130, 20, 25, hWnd, NULL, NULL, NULL);
    hEditCoeffA = CreateWindow(L"EDIT", L"-0.4", WS_CHILD | WS_VISIBLE | WS_BORDER, 40, plotHeight + 130, 50, 25, hWnd, NULL, NULL, NULL);

    CreateWindow(L"STATIC", L"B:", WS_CHILD | WS_VISIBLE, 190, plotHeight + 130, 20, 25, hWnd, NULL, NULL, NULL);
    hEditCoeffB = CreateWindow(L"EDIT", L"0.6", WS_CHILD | WS_VISIBLE | WS_BORDER, 220, plotHeight + 130, 50, 25, hWnd, NULL, NULL, NULL);

    CreateWindow(L"STATIC", L"Delay:", WS_CHILD | WS_VISIBLE, 370, plotHeight + 130, 50, 25, hWnd, NULL, NULL, NULL);
    hEditDelay = CreateWindow(L"EDIT", L"1.0", WS_CHILD | WS_VISIBLE | WS_BORDER, 430, plotHeight + 130, 50, 25, hWnd, NULL, NULL, NULL);
    CreateWindow(L"STATIC", L"Period (ms):", WS_VISIBLE | WS_CHILD,
        550, plotHeight + 130, 80, 25, hWnd, NULL, NULL, NULL);
    hSimPeriod = CreateWindow(L"EDIT", L"100", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER,
        640, plotHeight + 130, 100, 20, hWnd, NULL, NULL, NULL);

}
void SimulationUI::SaveConfiguration() {
    OPENFILENAME ofn;
    wchar_t fileName[MAX_PATH] = L"";
    ZeroMemory(&ofn, sizeof(ofn));

    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hWndMain;
    ofn.lpstrFilter = L"Configuration Files\0*.cfg\0All Files\0*.*\0";
    ofn.lpstrFile = fileName;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_OVERWRITEPROMPT;
    ofn.lpstrDefExt = L"cfg";

    if (GetSaveFileName(&ofn)) {
        std::ofstream outFile(fileName);
        if (outFile) {
            wchar_t buffer[64];

            GetWindowText(hEditPIDK, buffer, 64);
            outFile << "PID K: " << _wtof(buffer) << std::endl;

            GetWindowText(hEditPIDTI, buffer, 64);
            outFile << "PID TI: " << _wtof(buffer) << std::endl;

            GetWindowText(hEditPIDTD, buffer, 64);
            outFile << "PID TD: " << _wtof(buffer) << std::endl;

            GetWindowText(hEditCoeffA, buffer, 64);
            outFile << "Coeff A: " << _wtof(buffer) << std::endl;

            GetWindowText(hEditCoeffB, buffer, 64);
            outFile << "Coeff B: " << _wtof(buffer) << std::endl;

            GetWindowText(hEditDelay, buffer, 64);
            outFile << "Delay: " << _wtof(buffer) << std::endl;

            GetWindowText(hEditStdDev, buffer, 64);
            outFile << "StdDev: " << _wtof(buffer) << std::endl;

            outFile.close();
            MessageBox(hWndMain, L"Configuration saved successfully!", L"Success", MB_OK);
        }
    }
}

void SimulationUI::LoadConfiguration() {
    OPENFILENAME ofn;
    wchar_t fileName[MAX_PATH] = L"";
    ZeroMemory(&ofn, sizeof(ofn));

    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hWndMain;
    ofn.lpstrFilter = L"Configuration Files\0*.cfg\0All Files\0*.*\0";
    ofn.lpstrFile = fileName;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_FILEMUSTEXIST;
    ofn.lpstrDefExt = L"cfg";

    if (GetOpenFileName(&ofn)) {
        std::ifstream inFile(fileName);
        if (inFile) {
            std::string line;

            while (std::getline(inFile, line)) {
                size_t colonPos = line.find(":");
                if (colonPos == std::string::npos) continue;

                std::string key = line.substr(0, colonPos);
                double value = std::stod(line.substr(colonPos + 1));

                wchar_t buffer[64];
                swprintf(buffer, 64, L"%.2f", value);

                if (key == "PID K") SetWindowText(hEditPIDK, buffer);
                else if (key == "PID TI") SetWindowText(hEditPIDTI, buffer);
                else if (key == "PID TD") SetWindowText(hEditPIDTD, buffer);
                else if (key == "Coeff A") SetWindowText(hEditCoeffA, buffer);
                else if (key == "Coeff B") SetWindowText(hEditCoeffB, buffer);
                else if (key == "Delay") SetWindowText(hEditDelay, buffer);
                else if (key == "StdDev") SetWindowText(hEditStdDev, buffer);
            }

            inFile.close();
            MessageBox(hWndMain, L"Configuration loaded successfully!", L"Success", MB_OK);
        }
    }
}

void SimulationUI::StartSimulation() {
    wchar_t buffer[64];

    // 获取 ARX 模型参数
    GetWindowText(hEditCoeffA, buffer, 64);
    coeffA = _wtof(buffer);

    GetWindowText(hEditCoeffB, buffer, 64);
    coeffB = _wtof(buffer);

    GetWindowText(hEditDelay, buffer, 64);
    delay = static_cast<int>(_wtof(buffer));

    GetWindowText(hEditStdDev, buffer, 64);
    stdDev = _wtof(buffer);

    // 获取 PID 参数
    GetWindowText(hEditPIDK, buffer, 64);
    double k = _wtof(buffer);
    GetWindowText(hEditPIDTI, buffer, 64);
    double TI = _wtof(buffer);
    GetWindowText(hEditPIDTD, buffer, 64);
    double TD = _wtof(buffer);

    if (!pidController) {
        pidController = std::make_shared<PidController>(k, TI, TD);
    }
    else {
        pidController->setK(k);
        pidController->setTI(TI);
        pidController->setTD(TD);
    }

    arxModel.setACoefficients({ coeffA });
    arxModel.setBCoefficients({ coeffB });
    arxModel.setDelayOrder(delay);
    arxModel.setStandardDeviation(stdDev);

    memset(referenceData, 0, sizeof(referenceData));
    memset(simulationData, 0, sizeof(simulationData));
    memset(errorData, 0, sizeof(errorData));

    simulationStep = 0;
    dataCount = 0;
  
    GetWindowText(hSimPeriod, buffer, 10);
    int simPeriod = _wtoi(buffer);
    timerID = SetTimer(hWndMain, simPeriod, 50, NULL);
    if (!timerID) {
        MessageBox(hWndMain, L"Failed to start simulation.", L"Error", MB_OK | MB_ICONERROR);
        return;
    }
    

    //arxModel.setACoefficients({ 1.0 });
   // arxModel.setBCoefficients({ 1 });
    
    MessageBox(hWndMain, L"Simulation started successfully!", L"Success", MB_OK);
}

void SimulationUI::StopSimulation() {
    if (timerID) {
        KillTimer(hWndMain, timerID);
        timerID = 0;
    }
}

void SimulationUI::OnTimer() {
    if (simulationStep < 360) {
        double referenceValue = 1.0;
        double waveValue = waveGenerator->simulate();

        double error = referenceValue - simulationData[simulationStep - 1];
        double controlSignal = pidController ? pidController->simulate(error) : 0;
        double output = arxModel.simulate(controlSignal);

        simulationData[simulationStep] = output + waveValue;
        referenceData[simulationStep] = referenceValue;
        errorData[simulationStep] = error;

        ++simulationStep;
        dataCount = simulationStep;

        InvalidateRect(hWndMain, NULL, FALSE);
    }
    else {
        StopSimulation();
    }
}


void SimulationUI::DrawPlot(HDC hdc) {
    RECT rect;
    GetClientRect(hWndMain, &rect);
    int width = rect.right - rect.left;
    int height = rect.bottom / 2; // 绘图区域为上半部分
    RECT plotArea = { 50, 50, width - 50, height - 50 };

    // 背景填充
    HBRUSH brush = CreateSolidBrush(RGB(255, 255, 255));
    FillRect(hdc, &plotArea, brush);
    DeleteObject(brush);

    // 计算最大最小值
    double maxVal = -1e9;
    double minVal = 1e9;

    for (int i = 0; i < dataCount; ++i) {
        if (referenceData[i] > maxVal) maxVal = referenceData[i];
        if (simulationData[i] > maxVal) maxVal = simulationData[i];
        if (errorData[i] > maxVal) maxVal = errorData[i];

        if (referenceData[i] < minVal) minVal = referenceData[i];
        if (simulationData[i] < minVal) minVal = simulationData[i];
        if (errorData[i] < minVal) minVal = errorData[i];
    }

    if (maxVal == minVal) {
        maxVal += 1.0;  // 避免绘图范围为零
    }

    // 绘制网格线和 Y 坐标刻度
    HPEN gridPen = CreatePen(PS_DOT, 1, RGB(200, 200, 200));
    SelectObject(hdc, gridPen);
    HFONT hFont = CreateFont(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Arial");
    HFONT oldFont = (HFONT)SelectObject(hdc, hFont);

    for (int y = plotArea.top; y <= plotArea.bottom; y += (plotArea.bottom - plotArea.top) / 10) {
        MoveToEx(hdc, plotArea.left, y, NULL);
        LineTo(hdc, plotArea.right, y);

        // 计算对应的数值
        double value = maxVal - (maxVal - minVal) * (y - plotArea.top) / (plotArea.bottom - plotArea.top);

        // 绘制 Y 坐标数值
        wchar_t label[10];
        swprintf(label, 10, L"%.2f", value);
        TextOut(hdc, plotArea.left - 40, y - 8, label, wcslen(label));
    }
    DeleteObject(gridPen);

    // 绘制坐标轴
    HPEN axisPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0)); // 黑色实线
    SelectObject(hdc, axisPen);
    MoveToEx(hdc, plotArea.left, plotArea.bottom / 2, NULL);
    LineTo(hdc, plotArea.right, plotArea.bottom / 2); // X轴
    MoveToEx(hdc, plotArea.left, plotArea.top, NULL);
    LineTo(hdc, plotArea.left, plotArea.bottom); // Y轴
    DeleteObject(axisPen);

    // 添加坐标轴说明
    SetTextColor(hdc, RGB(0, 0, 0));
    SetBkMode(hdc, TRANSPARENT);
    TextOut(hdc, plotArea.right - 50, plotArea.bottom / 2 + 10, L"Time (ms)", 9); // 横轴标签
    TextOut(hdc, plotArea.left - 30, plotArea.top - 20, L"Value", 5);            // 纵轴标签

    SelectObject(hdc, oldFont);
    DeleteObject(hFont);

    // 绘制曲线（参考值、仿真值、误差值）
    // 参考值曲线
    HPEN refPen = CreatePen(PS_SOLID, 2, RGB(0, 255, 0));
    SelectObject(hdc, refPen);
    MoveToEx(hdc, plotArea.left, plotArea.bottom - static_cast<int>((referenceData[0] - minVal) / (maxVal - minVal) * (plotArea.bottom - plotArea.top)), NULL);
    for (int i = 1; i < dataCount; ++i) {
        int x = plotArea.left + i * (plotArea.right - plotArea.left) / dataCount;
        int y = plotArea.bottom - static_cast<int>((referenceData[i] - minVal) / (maxVal - minVal) * (plotArea.bottom - plotArea.top));
        LineTo(hdc, x, y);
    }
    DeleteObject(refPen);

    // 仿真输出曲线
    HPEN simPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 255));
    SelectObject(hdc, simPen);
    MoveToEx(hdc, plotArea.left, plotArea.bottom - static_cast<int>((simulationData[0] - minVal) / (maxVal - minVal) * (plotArea.bottom - plotArea.top)), NULL);
    for (int i = 1; i < dataCount; ++i) {
        int x = plotArea.left + i * (plotArea.right - plotArea.left) / dataCount;
        int y = plotArea.bottom - static_cast<int>((simulationData[i] - minVal) / (maxVal - minVal) * (plotArea.bottom - plotArea.top));
        LineTo(hdc, x, y);
    }
    DeleteObject(simPen);

    // 误差曲线
    HPEN errPen = CreatePen(PS_SOLID, 2, RGB(255, 0, 0));
    SelectObject(hdc, errPen);
    MoveToEx(hdc, plotArea.left, plotArea.bottom - static_cast<int>((errorData[0] - minVal) / (maxVal - minVal) * (plotArea.bottom - plotArea.top)), NULL);
    for (int i = 1; i < dataCount; ++i) {
        int x = plotArea.left + i * (plotArea.right - plotArea.left) / dataCount;
        int y = plotArea.bottom - static_cast<int>((errorData[i] - minVal) / (maxVal - minVal) * (plotArea.bottom - plotArea.top));
        LineTo(hdc, x, y);
    }
    DeleteObject(errPen);
    SetTextColor(hdc, RGB(0, 0, 0));
    TextOut(hdc, plotArea.left + 10, plotArea.top + 10, L"Reference (Green)", 17);
    TextOut(hdc, plotArea.left + 10, plotArea.top + 30, L"Output (Blue)", 13);
    TextOut(hdc, plotArea.left + 10, plotArea.top + 50, L"Setpoint (Red)", 14);
}


