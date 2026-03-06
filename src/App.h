#pragma once
#include "stdafx.h"

class App {
public:
    App();
    ~App();

    int Run();

private:
    HINSTANCE mhInstance;
    HWND mhWnd;
    HICON mhAppIcon;
    HICON mhTrayIcon;
    HICON mhTrayIconOff;

    static LRESULT CALLBACK WindowProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
    LRESULT handleMessage(UINT msg, WPARAM wParam, LPARAM lParam) const;

    bool registerWindowClass() const;
    bool createMainWindow();
    bool loadIcons();

    void onTrayIconCallback(WPARAM wParam, LPARAM lParam) const;
    void onTrayMenu(UINT menuItemId) const;

    void updateTrayTooltip() const;
    void updateTrayIcon() const;
};
