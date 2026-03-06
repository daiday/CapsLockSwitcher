#include "KeyboardHook.h"

HHOOK KeyboardHook::msHook = nullptr;
KeyboardHook::Callback KeyboardHook::msOnCapsLockUp = nullptr;
std::atomic<bool> KeyboardHook::msEnabled = true;
bool KeyboardHook::msCapsLockKeyDownIntercepted = false;

bool KeyboardHook::Install(const Callback &onCapsLockUp) {
    if (msHook) {
        return true;
    }

    msOnCapsLockUp = onCapsLockUp;
    msHook = ::SetWindowsHookExW(WH_KEYBOARD_LL, hookProc, ::GetModuleHandleW(nullptr), 0);

    return msHook != nullptr;
}

void KeyboardHook::Uninstall() {
    if (msHook) {
        ::UnhookWindowsHookEx(msHook);
        msHook = nullptr;
    }
    msOnCapsLockUp = nullptr;
}

LRESULT CALLBACK KeyboardHook::hookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    do {
        if (!msEnabled || nCode < 0) {
            break;
        }

        auto pKbdStruct = reinterpret_cast<PKBDLLHOOKSTRUCT>(lParam);

        // Check if CapsLock Key
        if (pKbdStruct->vkCode != VK_CAPITAL) {
            break;
        }

        // Check if Shift is pressed - if so, let CapsLock work normally
        if (::GetKeyState(VK_SHIFT) & 0x8000) {
            break;
        }

        // CapsLock alone: intercept and switch layout
        if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
            msCapsLockKeyDownIntercepted = true;
            return 1;
        }

        if (wParam == WM_KEYUP || wParam == WM_SYSKEYUP) {
            if (msCapsLockKeyDownIntercepted) {
                msCapsLockKeyDownIntercepted = false;
                if (msOnCapsLockUp) {
                    msOnCapsLockUp();
                }
                return 1;
            }
        }
    } while (false);


    return ::CallNextHookEx(msHook, nCode, wParam, lParam);
}
