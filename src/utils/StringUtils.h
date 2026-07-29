#ifndef GAMEOVERLAY_STRING_UTILS_H
#define GAMEOVERLAY_STRING_UTILS_H

// ==============================================================================
// GameOverlay Pro — StringUtils.h
// Набор вспомогательных функций для работы со строками: обрезка пробелов,
// разбиение по разделителям, изменение регистра, преобразование UTF-8 <-> Wide.
// ==============================================================================

#include <string>
#include <vector>

namespace GameOverlay::Utils {

    class StringUtils {
    public:
        // Удаление пробельных символов в начале строки
        static std::string TrimLeft(const std::string& str);

        // Удаление пробельных символов в конце строки
        static std::string TrimRight(const std::string& str);

        // Удаление пробельных символов с обоих концов
        static std::string Trim(const std::string& str);

        // Разделение строки по символу-разделителю
        static std::vector<std::string> Split(const std::string& str, char delimiter);

        // Преобразование всех символов к нижнему регистру
        static std::string ToLower(const std::string& str);

        // Преобразование всех символов к верхнему регистру
        static std::string ToUpper(const std::string& str);

        // Замена всех вхождений подстроки
        static std::string ReplaceAll(std::string str, const std::string& from, const std::string& to);

        // Конвертация из UTF-8 в Wide String (для WinAPI функций)
        static std::wstring Utf8ToWide(const std::string& utf8Str);

        // Конвертация из Wide String в UTF-8
        static std::string WideToUtf8(const std::wstring& wideStr);
    };

} // namespace GameOverlay::Utils

#endif // GAMEOVERLAY_STRING_UTILS_H
