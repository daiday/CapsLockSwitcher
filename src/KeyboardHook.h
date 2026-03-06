#pragma once
#include "stdafx.h"

#include <atomic>
#include <functional>

class KeyboardHook {
public:
    using Callback = std::function<void()>;

    KeyboardHook() = delete;

    static bool Install(const Callback &onCapsLockUp);
    static void Uninstall();
    static bool IsInstalled() { return msHook != nullptr; }
    static void SetEnabled(bool enabled) { msEnabled = enabled; }
    static bool IsEnabled() { return msEnabled; }

private:
    static HHOOK msHook;
    static Callback msOnCapsLockUp;
    static std::atomic<bool> msEnabled;
    static bool msCapsLockKeyDownIntercepted;

    static LRESULT CALLBACK hookProc(int nCode, WPARAM wParam, LPARAM lParam);
};
