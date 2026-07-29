// ==============================================================================
// GameOverlay Pro — StringUtils.cpp
// Реализация строковых утилит и конвертации кодировок (UTF-8 / WideString)
// ==============================================================================

#include "utils/StringUtils.h"
#include <algorithm>
#include <cctype>
#include <sstream>

#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
#include <windows.h>
#endif

namespace GameOverlay::Utils {

    std::string StringUtils::TrimLeft(const std::string& str) {
        auto start = std::find_if_not(str.begin(), str.end(), [](unsigned char c) {
            return std::isspace(c);
        });
        return std::string(start, str.end());
    }

    std::string StringUtils::TrimRight(const std::string& str) {
        auto end = std::find_if_not(str.rbegin(), str.rend(), [](unsigned char c) {
            return std::isspace(c);
        }).base();
        return std::string(str.begin(), end);
    }

    std::string StringUtils::Trim(const std::string& str) {
        return TrimLeft(TrimRight(str));
    }

    std::vector<std::string> StringUtils::Split(const std::string& str, char delimiter) {
        std::vector<std::string> tokens;
        std::stringstream ss(str);
        std::string token;
        while (std::getline(ss, token, delimiter)) {
            tokens.push_back(token);
        }
        return tokens;
    }

    std::string StringUtils::ToLower(const std::string& str) {
        std::string res = str;
        std::transform(res.begin(), res.end(), res.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
        return res;
    }

    std::string StringUtils::ToUpper(const std::string& str) {
        std::string res = str;
        std::transform(res.begin(), res.end(), res.begin(), [](unsigned char c) {
            return static_cast<char>(std::toupper(c));
        });
        return res;
    }

    std::string StringUtils::ReplaceAll(std::string str, const std::string& from, const std::string& to) {
        if (from.empty()) return str;
        size_t start_pos = 0;
        while ((start_pos = str.find(from, start_pos)) != std::string::npos) {
            str.replace(start_pos, from.length(), to);
            start_pos += to.length();
        }
        return str;
    }

    std::wstring StringUtils::Utf8ToWide(const std::string& utf8Str) {
#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
        if (utf8Str.empty()) return std::wstring();
        int size_needed = MultiByteToWideChar(CP_UTF8, 0, &utf8Str[0], (int)utf8Str.size(), NULL, 0);
        std::wstring wstrTo(size_needed, 0);
        MultiByteToWideChar(CP_UTF8, 0, &utf8Str[0], (int)utf8Str.size(), &wstrTo[0], size_needed);
        return wstrTo;
#else
        // Кроссплатформенная реализация-заглушка для тестов на Linux/POSIX
        return std::wstring(utf8Str.begin(), utf8Str.end());
#endif
    }

    std::string StringUtils::WideToUtf8(const std::wstring& wideStr) {
#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
        if (wideStr.empty()) return std::string();
        int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wideStr[0], (int)wideStr.size(), NULL, 0, NULL, NULL);
        std::string strTo(size_needed, 0);
        WideCharToMultiByte(CP_UTF8, 0, &wideStr[0], (int)wideStr.size(), &strTo[0], size_needed, NULL, NULL);
        return strTo;
#else
        return std::string(wideStr.begin(), wideStr.end());
#endif
    }

} // namespace GameOverlay::Utils
