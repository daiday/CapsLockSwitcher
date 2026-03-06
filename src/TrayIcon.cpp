#include "TrayIcon.h"
#include "KeyboardHook.h"
#include "LayoutSwitcher.h"
#include "RegistryHelper.h"
#include "Resource.h"

NOTIFYICONDATAW TrayIcon::msNid = {};
bool TrayIcon::msCreated = false;

bool TrayIcon::Create(HWND hWnd, HICON hIcon, const std::wstring &tooltip) {
    if (msCreated)
        return true;

    ZeroMemory(&msNid, sizeof(msNid));
    msNid.cbSize = sizeof(NOTIFYICONDATAW);
    msNid.hWnd = hWnd;
    msNid.uID = 1;
    msNid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP | NIF_SHOWTIP;
    msNid.uCallbackMessage = WM_TRAYICON;
    msNid.hIcon = hIcon;
    wcsncpy_s(msNid.szTip, tooltip.c_str(), _TRUNCATE);

    msCreated = ::Shell_NotifyIconW(NIM_ADD, &msNid) == TRUE;

    if (msCreated) {
        msNid.uVersion = NOTIFYICON_VERSION_4;
        ::Shell_NotifyIconW(NIM_SETVERSION, &msNid);
    }

    return msCreated;
}

void TrayIcon::Destroy() {
    if (msCreated) {
        ::Shell_NotifyIconW(NIM_DELETE, &msNid);
        msCreated = false;
    }
}

void TrayIcon::UpdateTooltip(const std::wstring &tooltip) {
    if (!msCreated)
        return;

    wcsncpy_s(msNid.szTip, tooltip.c_str(), _TRUNCATE);
    ::Shell_NotifyIconW(NIM_MODIFY, &msNid);
}

void TrayIcon::UpdateIcon(HICON hIcon) {
    if (!msCreated)
        return;

    msNid.hIcon = hIcon;
    ::Shell_NotifyIconW(NIM_MODIFY, &msNid);
}

void TrayIcon::ShowMenu(HWND hWnd, const MenuCallback &callback) {
    HMENU hMenu = ::CreatePopupMenu();
    if (!hMenu)
        return;

    ::AppendMenuW(hMenu, MF_STRING, IDM_ENABLE, L"Enable");
    ::AppendMenuW(hMenu, MF_STRING, IDM_AUTOSTART, L"Start With System");

    // Create submenu for switch method
    if (auto hMethodMenu = ::CreatePopupMenu()) {
        ::AppendMenuW(hMethodMenu, MF_STRING, IDM_METHOD_LANGCHANGE, L"LangChangeRequest");
        ::AppendMenuW(hMethodMenu, MF_STRING, IDM_METHOD_WINSPACE, L"Win+Space");
        ::AppendMenuW(hMethodMenu, MF_STRING, IDM_METHOD_CTRLSPACE, L"Ctrl+Space");
        ::AppendMenuW(hMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(hMethodMenu), L"Switch Method");

        // Check the current method
        if (LayoutSwitcher::GetSwitchMethod() == SwitchMethod::LangChange) {
            ::CheckMenuItem(hMethodMenu, IDM_METHOD_LANGCHANGE, MF_BYCOMMAND | MF_CHECKED);
        } else if (LayoutSwitcher::GetSwitchMethod() == SwitchMethod::WinSpace) {
            ::CheckMenuItem(hMethodMenu, IDM_METHOD_WINSPACE, MF_BYCOMMAND | MF_CHECKED);
        } else if (LayoutSwitcher::GetSwitchMethod() == SwitchMethod::CtrlSpace) {
            ::CheckMenuItem(hMethodMenu, IDM_METHOD_CTRLSPACE, MF_BYCOMMAND | MF_CHECKED);
        }
    }

    ::AppendMenuW(hMenu, MF_STRING, IDM_ABOUT, L"About...");
    ::AppendMenuW(hMenu, MF_SEPARATOR, 0, nullptr);
    ::AppendMenuW(hMenu, MF_STRING, IDM_EXIT, L"Exit");

    if (KeyboardHook::IsEnabled()) {
        ::CheckMenuItem(hMenu, IDM_ENABLE, MF_BYCOMMAND | MF_CHECKED);
    }

    if (RegistryHelper::IsAutoStart()) {
        ::CheckMenuItem(hMenu, IDM_AUTOSTART, MF_BYCOMMAND | MF_CHECKED);
    }

    POINT cursor;
    ::GetCursorPos(&cursor);

    ::SetForegroundWindow(hWnd);
    ::PostMessageW(hWnd, WM_NULL, 0, 0);

    UINT result = ::TrackPopupMenu(hMenu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTALIGN | TPM_BOTTOMALIGN, cursor.x,
                                   cursor.y, 0, hWnd, nullptr);

    ::DestroyMenu(hMenu);

    if (callback && result != 0) {
        callback(result);
    }
}
