#include <windows.h>
#include "API.h"

LRESULT CALLBACK WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    static SimulationUI* ui = nullptr;

    switch (uMsg) {
    case WM_CREATE:
        ui = new SimulationUI();
        ui->InitializeUI(hWnd);
        break;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case 1001: // Start Simulation
            if (ui) ui->StartSimulation();
            break;
        case 1002: // Stop Simulation
            if (ui) ui->StopSimulation();
            break;
        case 1003: // Save Configuration
            if (ui) ui->SaveConfiguration();
            break;
        case 1004: // Load Configuration
            if (ui) ui->LoadConfiguration();
            break;
        case 2001: // Square Wave
            ui->waveGenerator = std::make_shared<GeneratorSquare>(ui->baseGenerator, 1.0, 30, 30);
            MessageBox(hWnd, L"Square Wave added!", L"Generator", MB_OK);
            break;

        case 2002: // Sine Wave
            ui->waveGenerator = std::make_shared<GeneratorSine>(ui->baseGenerator, 1.0, 360);
            MessageBox(hWnd, L"Sine Wave added!", L"Generator", MB_OK);
            break;

        case 2003: // Noise
            ui->waveGenerator = std::make_shared<GeneratorNoise>(ui->baseGenerator, 0.2);
            MessageBox(hWnd, L"Noise added!", L"Generator", MB_OK);
            break;


        default:
            break;
        }
        break;



    case WM_TIMER:
        if (ui) ui->OnTimer();
        break;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        if (ui) ui->DrawPlot(hdc);
        EndPaint(hWnd, &ps);
        break;
    }

    case WM_DESTROY:
        delete ui;
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, uMsg, wParam, lParam);
    }
    return 0;
}

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"SimulationClass";

    RegisterClass(&wc);

    HWND hWnd = CreateWindowEx(0, L"SimulationClass", L"PID Simulation GUI",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
        800, 600, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd) return -1;

    ShowWindow(hWnd, nCmdShow);

    MSG msg = {};
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return static_cast<int>(msg.wParam);
}
