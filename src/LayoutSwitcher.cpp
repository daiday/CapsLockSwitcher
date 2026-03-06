#include "LayoutSwitcher.h"


SwitchMethod LayoutSwitcher::msSwitchMethod = SwitchMethod::LangChange;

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

    ::SendInput(4, inputs, sizeof(INPUT));
}

void LayoutSwitcher::SendCtrlSpace() {
    INPUT inputs[4] = {};

    // Press LCtrl
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_LCONTROL;

    // Press Space
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = VK_SPACE;

    // Release Space
    inputs[2].type = INPUT_KEYBOARD;
    inputs[2].ki.wVk = VK_SPACE;
    inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;

    // Release LCtrl
    inputs[3].type = INPUT_KEYBOARD;
    inputs[3].ki.wVk = VK_LCONTROL;
    inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;

    ::SendInput(4, inputs, sizeof(INPUT));
}

void LayoutSwitcher::SendLangChange() {
    static bool sInitialised = false;
    static std::vector<HKL> sLayouts;
    static size_t sCurrent = 0;
    if (!sInitialised) {
        int count = ::GetKeyboardLayoutList(0, nullptr);
        if (count < 2) {
            return;
        }
        sLayouts.resize(count);
        ::GetKeyboardLayoutList(count, sLayouts.data());

        auto hkl = ::GetKeyboardLayout(0);
        for (int i = 0; i < count; ++i) {
            if (sLayouts[i] == hkl) {
                sCurrent = i;
                break;
            }
        }

        sInitialised = true;
    }

    HWND hWndForeground = ::GetForegroundWindow();
    if (!hWndForeground)
        return;

    sCurrent = (sCurrent + 1) % sLayouts.size();

    auto nextLayout = sLayouts[sCurrent];
    ::PostMessageW(hWndForeground, WM_INPUTLANGCHANGEREQUEST, 0, reinterpret_cast<LPARAM>(nextLayout));
}

void LayoutSwitcher::SwitchToNextLayout() {
    if (msSwitchMethod == SwitchMethod::LangChange) {
        SendLangChange();
    } else if (msSwitchMethod == SwitchMethod::WinSpace) {
        SendWinSpace();
    } else if (msSwitchMethod == SwitchMethod::CtrlSpace) {
        SendCtrlSpace();
    }
}

void LayoutSwitcher::SetSwitchMethod(SwitchMethod method) { msSwitchMethod = method; }

SwitchMethod LayoutSwitcher::GetSwitchMethod() { return msSwitchMethod; }
