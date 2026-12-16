#include <stdlib.h>
#include <windows.h>

#include "cxx_alloc.hpp"
#include "unicode.hpp"

char *from_utf16_to_utf8(const wchar_t *str, reclausns::error &error) noexcept
{
    auto strLen = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, str, -1, nullptr, 0, nullptr, nullptr);
    if (strLen == 0)
    {
        auto win32Error = GetLastError();
        error.set_code(reclausns::error::codes::unicode_error, "Unable to determine length of UTF-16 string, error %lu", win32Error);
        return nullptr;
    }

    auto result = new char[strLen]{'\0'};
    if (!result)
    {
        error.set_code(reclausns::error::codes::bad_memory_allocation, "Unable to allocate %d bytes of memory", strLen);
        return nullptr;
    }

    auto written = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, str, -1, result, strLen, nullptr, nullptr);
    if (written == 0)
    {
        auto win32Error = GetLastError();
        delete[] result;
        error.set_code(reclausns::error::codes::unicode_error, "Unable to convert UTF-16 string to UTF-8, error %lu", win32Error);
        return nullptr;
    }

    return result;
}

wchar_t *from_utf8_to_utf16(const char *str, reclausns::error &error) noexcept
{
    auto strLen = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, str, -1, nullptr, 0);
    if (strLen == 0)
    {
        auto win32Error = GetLastError();
        error.set_code(reclausns::error::codes::unicode_error, "Unable to determine length of UTF-8 string, error %lu", win32Error);
        return nullptr;
    }

    auto result = new wchar_t[strLen]{'\0'};
    if (!result)
    {
        error.set_code(reclausns::error::codes::bad_memory_allocation, "Unable to allocate %zu bytes of memory", (static_cast<size_t>(strLen) * sizeof(wchar_t)));
        return nullptr;
    }

    auto written = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, str, -1, result, strLen);
    if (written == 0)
    {
        auto win32Error = GetLastError();
        delete[] result;
        error.set_code(reclausns::error::codes::unicode_error, "Unable to convert UTF-8 string to UTF-16, error %lu", win32Error);
        return nullptr;
    }

    return result;
}
