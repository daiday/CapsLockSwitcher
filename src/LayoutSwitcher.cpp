#include "LayoutSwitcher.h"

std::vector<HKL> LayoutSwitcher::msLayouts;
bool LayoutSwitcher::msInitialized = false;
int LayoutSwitcher::msCurrentIndex = 0;
SwitchMethod LayoutSwitcher::msSwitchMethod = SwitchMethod::Direct;

void LayoutSwitcher::initialize() {
    if (msInitialized) return;

    int count = GetKeyboardLayoutList(0, nullptr);
    if (count > 0) {
        msLayouts.resize(count);
        GetKeyboardLayoutList(count, msLayouts.data());
    }

    msInitialized = true;
}

void LayoutSwitcher::SendWinSpace() {
    INPUT inputs[4] = {};

    // Press Win
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_LWIN;

    // Press Space
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = VK_SPACE;

    // Release Space
    inputs[2].type = INPUT_KEYBOARD;
    inputs[2].ki.wVk = VK_SPACE;
    inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;

    // Release Win
    inputs[3].type = INPUT_KEYBOARD;
    inputs[3].ki.wVk = VK_LWIN;
    inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;

    SendInput(4, inputs, sizeof(INPUT));
}

void LayoutSwitcher::SwitchToNextLayout() {
    if (msSwitchMethod == SwitchMethod::WinSpace) {
        SendWinSpace();
        return;
    }

    // Direct method
    initialize();

    if (msLayouts.size() < 2)
        return;

    HWND hWndForeground = GetForegroundWindow();
    if (!hWndForeground)
        return;

    msCurrentIndex = (msCurrentIndex + 1) % static_cast<int>(msLayouts.size());

    PostMessageW(
        hWndForeground,
        WM_INPUTLANGCHANGEREQUEST,
        0,
        reinterpret_cast<LPARAM>(msLayouts[msCurrentIndex])
    );
}

void LayoutSwitcher::SetSwitchMethod(SwitchMethod method) {
    msSwitchMethod = method;
}

SwitchMethod LayoutSwitcher::GetSwitchMethod() {
    return msSwitchMethod;
}

HKL LayoutSwitcher::GetCurrentLayout() {
    return GetKeyboardLayout(0);
}

int LayoutSwitcher::GetLayoutCount() {
    initialize();
    return static_cast<int>(msLayouts.size());
}
