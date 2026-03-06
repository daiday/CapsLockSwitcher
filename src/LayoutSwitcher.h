#pragma once
#include "stdafx.h"

#include <vector>

enum class SwitchMethod { LangChange, WinSpace, CtrlSpace };

class LayoutSwitcher {
public:
    static void SwitchToNextLayout();
    static void SetSwitchMethod(SwitchMethod method);
    static SwitchMethod GetSwitchMethod();

private:
    static std::vector<HKL> msLayouts;
    static bool msInitialized;
    static int msCurrentIndex;
    static SwitchMethod msSwitchMethod;

    static void SendWinSpace();
    static void SendCtrlSpace();
    static void SendLangChange();
};
