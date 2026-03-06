#pragma once
#include "stdafx.h"

#include <functional>
#include <string>

class TrayIcon {
public:
    TrayIcon() = delete;
    using MenuCallback = std::function<void(UINT menuItemId)>;

    static bool Create(HWND hWnd, HICON hIcon, const std::wstring &tooltip);
    static void Destroy();
    static void UpdateTooltip(const std::wstring &tooltip);
    static void UpdateIcon(HICON hIcon);
    static void ShowMenu(HWND hWnd, const MenuCallback &callback);

private:
    static NOTIFYICONDATAW msNid;
    static bool msCreated;
};
