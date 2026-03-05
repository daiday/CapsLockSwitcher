#pragma once
#include <string>
#include <functional>
#include <windows.h>

class TrayIcon
{
public:
    using MenuCallback = std::function<void(UINT menuItemId)>;

    static bool Create(HWND hwnd, HICON hIcon, const std::wstring &tooltip);
    static void Destroy();
    static void UpdateTooltip(const std::wstring &tooltip);
    static void UpdateIcon(HICON hIcon);
    static void ShowMenu(HWND hwnd, MenuCallback callback);

private:
    TrayIcon() = delete;

    static NOTIFYICONDATAW msNid;
    static bool msCreated;
};
