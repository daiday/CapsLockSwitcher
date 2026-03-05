#include "KeyboardHook.h"
#include "LayoutSwitcher.h"

HHOOK KeyboardHook::msHook = nullptr;
KeyboardHook::Callback KeyboardHook::msOnCapsLockUp = nullptr;
bool KeyboardHook::msEnabled = true;
bool KeyboardHook::msCapsLockKeyDownIntercepted = false;

bool KeyboardHook::Install(const Callback &onCapsLockUp) {
    if (msHook) return true;

    msOnCapsLockUp = onCapsLockUp;
    msHook = SetWindowsHookExW(WH_KEYBOARD_LL, hookProc, GetModuleHandleW(nullptr), 0);

    return msHook != nullptr;
}

void KeyboardHook::Uninstall() {
    if (msHook) {
        UnhookWindowsHookEx(msHook);
        msHook = nullptr;
    }
    msOnCapsLockUp = nullptr;
}

LRESULT CALLBACK KeyboardHook::hookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode >= 0 && msEnabled) {
        auto pKbdStruct = reinterpret_cast<PKBDLLHOOKSTRUCT>(lParam);

        if (pKbdStruct->vkCode == VK_CAPITAL) {
            // Check if Shift is pressed - if so, let CapsLock work normally
            bool shiftPressed = (GetKeyState(VK_SHIFT) & 0x8000) != 0;

            if (shiftPressed) {
                // Shift + CapsLock: let it pass through for normal CapsLock behavior
                return CallNextHookEx(msHook, nCode, wParam, lParam);
            }

            // CapsLock alone: intercept and switch layout
            if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
                msCapsLockKeyDownIntercepted = true;
                return 1;
            } else if (wParam == WM_KEYUP || wParam == WM_SYSKEYUP) {
                if (msCapsLockKeyDownIntercepted) {
                    msCapsLockKeyDownIntercepted = false;
                    if (msOnCapsLockUp) {
                        msOnCapsLockUp();
                    }
                    return 1;
                }
            }
        }
    }

    return CallNextHookEx(msHook, nCode, wParam, lParam);
}
