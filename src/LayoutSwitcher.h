#pragma once
#include "stdafx.h"

#include <vector>

enum class SwitchMethod {
    Direct,
    WinSpace
};

class LayoutSwitcher {
public:
    static void SwitchToNextLayout();
    static HKL GetCurrentLayout();
    static int GetLayoutCount();
    static void SetSwitchMethod(SwitchMethod method);
    static SwitchMethod GetSwitchMethod();

private:
    static std::vector<HKL> msLayouts;
    static bool msInitialized;
    static int msCurrentIndex;
    static SwitchMethod msSwitchMethod;

    static void initialize();
    static void SendWinSpace();
};
