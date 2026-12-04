#include <windows.h>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>

namespace {
using Clock = std::chrono::steady_clock;

LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_INPUT) {
        UINT size = 0;
        GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, nullptr, &size, sizeof(RAWINPUTHEADER));
        if (size == 0) return 0;
        std::string storage(size, '\0');
        if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, storage.data(), &size, sizeof(RAWINPUTHEADER)) == static_cast<UINT>(-1)) return 0;
        const auto* input = reinterpret_cast<const RAWINPUT*>(storage.data());
        if (input->header.dwType == RIM_TYPEMOUSE) {
            static const auto started = Clock::now();
            const auto elapsed = std::chrono::duration<double, std::milli>(Clock::now() - started).count();
            const auto& mouse = input->data.mouse;
            std::cout << std::fixed << std::setprecision(3) << elapsed << " ms"
                      << " dx=" << mouse.lLastX << " dy=" << mouse.lLastY
                      << " buttons=0x" << std::hex << mouse.usButtonFlags << std::dec << '\n';
        }
    }
    if (message == WM_DESTROY) PostQuitMessage(0);
    return DefWindowProcW(window, message, wParam, lParam);
}
}

int wmain() {
    const wchar_t* className = L"BNQQInputLab";
    WNDCLASSW klass{};
    klass.lpfnWndProc = WindowProc;
    klass.hInstance = GetModuleHandleW(nullptr);
    klass.lpszClassName = className;
    if (!RegisterClassW(&klass)) return 1;
    HWND window = CreateWindowExW(0, className, L"BNQQ Input Lab", 0, 0, 0, 0, 0, nullptr, nullptr, klass.hInstance, nullptr);
    if (!window) return 2;
    RAWINPUTDEVICE device{};
    device.usUsagePage = 0x01;
    device.usUsage = 0x02;
    device.dwFlags = RIDEV_INPUTSINK;
    device.hwndTarget = window;
    if (!RegisterRawInputDevices(&device, 1, sizeof(device))) return 3;
    std::cout << "BNQQ Input Lab - raw mouse telemetry\nClose with Ctrl+C.\n";
    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return 0;
}
