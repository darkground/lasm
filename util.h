#pragma once
#include <optional>
#include <string>
#include <vector>

/**
 *  @brief Execution options for BASS Interpreter.
 */
struct ExecutionOptions {
    bool debugger = false;
    bool silent = false;
    bool continueOnError = false;
    bool dump = false;
    bool secure = false;
    bool compact = false;
    size_t memory = 512;
    size_t depth = 128;
    std::optional<std::string> inputFile = std::nullopt;
    std::vector<std::wstring> args;
};

struct wstring_hash {
    using is_transparent = void;
    [[nodiscard]] size_t operator()(const wchar_t* txt) const {
        return std::hash<std::wstring_view>{}(txt);
    }
    [[nodiscard]] size_t operator()(std::wstring_view txt) const {
        return std::hash<std::wstring_view>{}(txt);
    }
    [[nodiscard]] size_t operator()(const std::wstring& txt) const {
        return std::hash<std::wstring>{}(txt);
    }
};

template <typename T>
T to_numeric(const std::wstring_view& wsv);

wchar_t wescape(wchar_t sy);
std::wstring wrepr(wchar_t sy);
std::wstring to_wstring(const char* input);
std::wstring to_upper(const std::wstring& input);
std::wstring to_lower(const std::wstring& input);

std::string bflags();