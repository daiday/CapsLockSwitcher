#pragma once
#include <functional>
#include <windows.h>

class KeyboardHook {
public:
    using Callback = std::function<void()>;

    static bool Install(const Callback &onCapsLockUp);
    static void Uninstall();
    static bool IsInstalled() { return msHook != nullptr; }
    static void SetEnabled(bool enabled) { msEnabled = enabled; }
    static bool IsEnabled() { return msEnabled; }

private:
    KeyboardHook() = delete;

    static HHOOK msHook;
    static Callback msOnCapsLockUp;
    static bool msEnabled;
    static bool msCapsLockKeyDownIntercepted;

    static LRESULT CALLBACK hookProc(int nCode, WPARAM wParam, LPARAM lParam);
};
