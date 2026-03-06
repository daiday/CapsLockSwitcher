#include "App.h"
#include "Resource.h"
#include "def.h"
#include "TrayIcon.h"
#include "KeyboardHook.h"
#include "LayoutSwitcher.h"
#include "RegistryHelper.h"

App::App() :
    mhInstance(::GetModuleHandleW(nullptr)), mhWnd(nullptr), mhAppIcon(nullptr), mhTrayIcon(nullptr),
    mhTrayIconOff(nullptr) {}

App::~App() {
    TrayIcon::Destroy();
    KeyboardHook::Uninstall();

    if (mhAppIcon) {
        ::DestroyIcon(mhAppIcon);
    }
    if (mhTrayIcon) {
        ::DestroyIcon(mhTrayIcon);
    }
    if (mhTrayIconOff) {
        ::DestroyIcon(mhTrayIconOff);
    }
}

bool App::loadIcons() {
    // Load app icon for window class
    int iconSize = std::max(32, ::GetSystemMetrics(SM_CXICON));

    mhAppIcon = static_cast<HICON>(
        ::LoadImageW(mhInstance, MAKEINTRESOURCEW(IDI_APPICON), IMAGE_ICON, iconSize, iconSize, LR_DEFAULTCOLOR));

    if (!mhAppIcon) {
        mhAppIcon = ::LoadIconW(nullptr, IDI_APPLICATION);
    }

    // Load tray icons
    int trayIconSize = std::max(16, ::GetSystemMetrics(SM_CXSMICON));

    mhTrayIcon = static_cast<HICON>(::LoadImageW(mhInstance, MAKEINTRESOURCEW(IDI_TRAYICON), IMAGE_ICON, trayIconSize,
                                                 trayIconSize, LR_DEFAULTCOLOR));

    mhTrayIconOff = static_cast<HICON>(::LoadImageW(mhInstance, MAKEINTRESOURCEW(IDI_TRAYICON_OFF), IMAGE_ICON,
                                                    trayIconSize, trayIconSize, LR_DEFAULTCOLOR));

    // Fallbacks
    if (!mhTrayIcon) {
        mhTrayIcon = mhAppIcon;
    }
    if (!mhTrayIconOff) {
        mhTrayIconOff = mhAppIcon;
    }

    return mhAppIcon != nullptr && mhTrayIcon != nullptr && mhTrayIconOff != nullptr;
}

bool App::registerWindowClass() const {
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = 0;
    wc.lpfnWndProc = WindowProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = mhInstance;
    wc.hIcon = mhAppIcon;
    wc.hCursor = nullptr;
    wc.hbrBackground = nullptr;
    wc.lpszMenuName = nullptr;
    wc.lpszClassName = APP_NAME;
    wc.hIconSm = mhAppIcon;

    return ::RegisterClassExW(&wc) != 0;
}

bool App::createMainWindow() {
    mhWnd = ::CreateWindowExW(0, APP_NAME, APP_NAME, 0, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
                              HWND_MESSAGE, nullptr, mhInstance, this);
    return mhWnd != nullptr;
}

void App::updateTrayIcon() const {
    if (KeyboardHook::IsEnabled()) {
        TrayIcon::UpdateIcon(mhTrayIcon);
    } else {
        TrayIcon::UpdateIcon(mhTrayIconOff);
    }
}

void App::updateTrayTooltip() const {
    std::wstring tooltip = APP_NAME;
    if (KeyboardHook::IsEnabled()) {
        tooltip += L" - Enabled";
    } else {
        tooltip += L" - Disabled";
    }
    TrayIcon::UpdateTooltip(tooltip);
}

void App::onTrayIconCallback(WPARAM wParam, LPARAM lParam) const {
    if (LOWORD(lParam) == WM_RBUTTONUP) {
        TrayIcon::ShowMenu(mhWnd, [this](UINT menuItemId) { onTrayMenu(menuItemId); });
    } else if (LOWORD(lParam) == WM_LBUTTONDBLCLK) {
        // Double click to toggle
        this->onTrayMenu(IDM_ENABLE);
    }
}

void App::onTrayMenu(UINT menuItemId) const {
    switch (menuItemId) {
        case IDM_ENABLE: {
            bool newState = !KeyboardHook::IsEnabled();
            KeyboardHook::SetEnabled(newState);
            RegistryHelper::SetValue(L"Enabled", newState ? 1 : 0);
            this->updateTrayIcon();
            this->updateTrayTooltip();
            break;
        }
        case IDM_AUTOSTART: {
            bool currentState = RegistryHelper::IsAutoStart();
            bool newState = !currentState;
            RegistryHelper::SetAutoStart(newState);
            break;
        }
        case IDM_METHOD_LANGCHANGE: {
            LayoutSwitcher::SetSwitchMethod(SwitchMethod::LangChange);
            RegistryHelper::SetValue(L"SwitchMethod", 0);
            break;
        }
        case IDM_METHOD_WINSPACE: {
            LayoutSwitcher::SetSwitchMethod(SwitchMethod::WinSpace);
            RegistryHelper::SetValue(L"SwitchMethod", 1);
            break;
        }
        case IDM_METHOD_CTRLSPACE: {
            LayoutSwitcher::SetSwitchMethod(SwitchMethod::CtrlSpace);
            RegistryHelper::SetValue(L"SwitchMethod", 2);
            break;
        }
        case IDM_ABOUT: {
            std::wstring aboutText = std::wstring(APP_NAME) + L"\n\n";
            aboutText += L"Version: " + std::wstring(APP_VERSION) + L"\n\n";
            aboutText += L"A lightweight tool to switch keyboard layouts\n";
            aboutText += L"using the CapsLock key.\n\n";
            aboutText += L"Features:\n";
            aboutText += L"  - Press CapsLock to switch between keyboard layouts\n";
            aboutText += L"  - Press Shift+CapsLock for standard CapsLock behavior\n";
            aboutText += L"  - Double-click tray icon to enable/disable\n";
            aboutText += L"  - Auto-start with Windows option\n\n";
            aboutText +=
                L"You may restart the app if you change the keyboard layouts(for Switch Method: LangChangeRequest)";
            aboutText += L"Created with assistance from GLM";
            ::MessageBoxW(mhWnd, aboutText.c_str(), L"About CapsLock Switcher", MB_OK | MB_ICONINFORMATION);
            break;
        }
        case IDM_EXIT:
            ::PostMessageW(mhWnd, WM_QUIT, 0, 0);
            break;
        default:
            break;
    }
}

LRESULT App::handleMessage(UINT msg, WPARAM wParam, LPARAM lParam) const {
    switch (msg) {
        case WM_CREATE:
            return 0;

        case WM_TRAYICON:
            this->onTrayIconCallback(wParam, lParam);
            return 0;

        case WM_DESTROY:
            ::PostQuitMessage(0);
            return 0;
        default:
            break;
    }

    return ::DefWindowProcW(mhWnd, msg, wParam, lParam);
}

LRESULT CALLBACK App::WindowProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    App *pApp = nullptr;

    if (msg == WM_CREATE) {
        const auto *pCreate = reinterpret_cast<CREATESTRUCTW *>(lParam);
        pApp = static_cast<App *>(pCreate->lpCreateParams);
        ::SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pApp));
    } else {
        pApp = reinterpret_cast<App *>(::GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    }

    if (pApp) {
        return pApp->handleMessage(msg, wParam, lParam);
    }

    return ::DefWindowProcW(hWnd, msg, wParam, lParam);
}

int App::Run() {
    // Check single instance
    HANDLE hMutex = ::CreateMutexW(nullptr, TRUE, APP_MUTEX_NAME);
    if (::GetLastError() == ERROR_ALREADY_EXISTS) {
        if (hMutex) {
            ::CloseHandle(hMutex);
        }
        ::MessageBoxW(nullptr, L"Program is already running", APP_NAME, MB_OK | MB_ICONINFORMATION);
        return 0;
    }

    // Load settings
    DWORD enabled = 1;
    RegistryHelper::GetValue(L"Enabled", enabled);
    bool startEnabled = (enabled != 0);

    DWORD switchMethod = 0;
    RegistryHelper::GetValue(L"SwitchMethod", switchMethod);
    LayoutSwitcher::SetSwitchMethod(switchMethod == 1 ? SwitchMethod::WinSpace : SwitchMethod::LangChange);

    // Initialize
    if (!this->loadIcons()) {
        ::MessageBoxW(nullptr, L"loadIcons failed", APP_NAME, MB_OK | MB_ICONERROR);
        return 1;
    }

    if (!this->registerWindowClass()) {
        ::MessageBoxW(nullptr, L"registerWindowClass failed", APP_NAME, MB_OK | MB_ICONERROR);
        return 1;
    }

    if (!this->createMainWindow()) {
        ::MessageBoxW(nullptr, L"createMainWindow failed", APP_NAME, MB_OK | MB_ICONERROR);
        return 1;
    }

    // Create tray icon with initial icon based on enabled state
    HICON initialIcon = startEnabled ? mhTrayIcon : mhTrayIconOff;
    if (!TrayIcon::Create(mhWnd, initialIcon, APP_NAME)) {
        ::MessageBoxW(nullptr, L"TrayIcon::Create failed", APP_NAME, MB_OK | MB_ICONERROR);
        return 1;
    }
    this->updateTrayTooltip();

    // Install keyboard hook
    KeyboardHook::SetEnabled(startEnabled);
    if (!KeyboardHook::Install([]() { LayoutSwitcher::SwitchToNextLayout(); })) {
        ::MessageBoxW(nullptr, L"KeyboardHook::Install failed", APP_NAME, MB_OK | MB_ICONERROR);
    }

    // Message loop
    MSG msg;
    while (::GetMessageW(&msg, nullptr, 0, 0)) {
        ::TranslateMessage(&msg);
        ::DispatchMessageW(&msg);
    }

    // Cleanup
    if (hMutex) {
        ::CloseHandle(hMutex);
    }

    return static_cast<int>(msg.wParam);
}
