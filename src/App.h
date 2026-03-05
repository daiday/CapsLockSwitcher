#pragma once
#include <windows.h>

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
    LRESULT handleMessage(UINT msg, WPARAM wParam, LPARAM lParam);

    [[nodiscard]] bool registerWindowClass() const;
    bool createMainWindow();
    bool loadIcons();

    void onTrayIconCallback(WPARAM wParam, LPARAM lParam);
    void onTrayMenu(UINT menuItemId);

    void updateTrayTooltip();
    void updateTrayIcon();
};
