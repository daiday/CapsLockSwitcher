#include "RegistryHelper.h"
#include "Version.h"

bool RegistryHelper::SetValue(const std::wstring& name, DWORD value) {
    HKEY hKey;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, REGISTRY_KEY, 0, nullptr,
                        REG_OPTION_NON_VOLATILE, KEY_WRITE, nullptr, &hKey, nullptr) != ERROR_SUCCESS) {
        return false;
    }

    DWORD size = sizeof(DWORD);
    bool result = (RegSetValueExW(hKey, name.c_str(), 0, REG_DWORD,
                                  reinterpret_cast<const BYTE*>(&value), size) == ERROR_SUCCESS);
    RegCloseKey(hKey);
    return result;
}

bool RegistryHelper::GetValue(const std::wstring& name, DWORD& defaultValue) {
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, REGISTRY_KEY, 0, KEY_READ, &hKey) != ERROR_SUCCESS) {
        return defaultValue;
    }

    DWORD value = 0;
    DWORD size = sizeof(DWORD);
    DWORD type = REG_DWORD;

    if (RegQueryValueExW(hKey, name.c_str(), nullptr, &type,
                         reinterpret_cast<BYTE*>(&value), &size) != ERROR_SUCCESS) {
        RegCloseKey(hKey);
        return defaultValue;
    }

    RegCloseKey(hKey);
    defaultValue = value;
    return true;
}

bool RegistryHelper::SetStringValue(const std::wstring& name, const std::wstring& value) {
    HKEY hKey;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, REGISTRY_KEY, 0, nullptr,
                        REG_OPTION_NON_VOLATILE, KEY_WRITE, nullptr, &hKey, nullptr) != ERROR_SUCCESS) {
        return false;
    }

    DWORD size = static_cast<DWORD>(value.size() + 1) * sizeof(wchar_t);
    bool result = (RegSetValueExW(hKey, name.c_str(), 0, REG_SZ,
                                  reinterpret_cast<const BYTE*>(value.c_str()), size) == ERROR_SUCCESS);
    RegCloseKey(hKey);
    return result;
}

std::wstring RegistryHelper::GetStringValue(const std::wstring& name, const std::wstring& defaultValue) {
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, REGISTRY_KEY, 0, KEY_READ, &hKey) != ERROR_SUCCESS) {
        return defaultValue;
    }

    wchar_t buffer[MAX_PATH] = {0};
    DWORD size = sizeof(buffer);
    DWORD type = REG_SZ;

    if (RegQueryValueExW(hKey, name.c_str(), nullptr, &type,
                         reinterpret_cast<BYTE*>(buffer), &size) != ERROR_SUCCESS) {
        RegCloseKey(hKey);
        return defaultValue;
    }

    RegCloseKey(hKey);
    return std::wstring(buffer);
}

bool RegistryHelper::SetAutoStart(bool enable) {
    HKEY hKey;
    if (RegCreateKeyExW(HKEY_CURRENT_USER,
                        L"Software\\Microsoft\\Windows\\CurrentVersion\\Run",
                        0, nullptr, REG_OPTION_NON_VOLATILE, KEY_WRITE, nullptr, &hKey, nullptr) != ERROR_SUCCESS) {
        return false;
    }

    if (enable) {
        wchar_t modulePath[MAX_PATH];
        GetModuleFileNameW(nullptr, modulePath, MAX_PATH);

        DWORD size = static_cast<DWORD>((wcslen(modulePath) + 1) * sizeof(wchar_t));
        bool result = (RegSetValueExW(hKey, APP_NAME, 0, REG_SZ,
                                      reinterpret_cast<const BYTE*>(modulePath), size) == ERROR_SUCCESS);
        RegCloseKey(hKey);
        return result;
    } else {
        RegDeleteValueW(hKey, APP_NAME);
        RegCloseKey(hKey);
        return true;
    }
}

bool RegistryHelper::IsAutoStart() {
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                      L"Software\\Microsoft\\Windows\\CurrentVersion\\Run",
                      0, KEY_READ, &hKey) != ERROR_SUCCESS) {
        return false;
    }

    DWORD size = 0;
    bool exists = (RegQueryValueExW(hKey, APP_NAME, nullptr, nullptr, nullptr, &size) == ERROR_SUCCESS);
    RegCloseKey(hKey);
    return exists;
}
