#pragma once
#include <windows.h>
#include <string>

class RegistryHelper {
public:
    static bool SetValue(const std::wstring& name, DWORD value);
    static bool GetValue(const std::wstring& name, DWORD& defaultValue);
    static bool SetStringValue(const std::wstring& name, const std::wstring& value);
    static std::wstring GetStringValue(const std::wstring& name, const std::wstring& defaultValue);

    // Auto-start registry operations
    static bool SetAutoStart(bool enable);
    static bool IsAutoStart();
};
