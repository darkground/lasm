#include <algorithm>
#include <cstring>
#include <cwctype>
#include <sstream>

#include "build.h"
#include "util.h"

/**
 *  @brief Converts a given character to its escaped equivalent.
 *
 *  This method takes a single character and returns its escaped equivalent, if it exists.
 *  For example, passing 'n' will return '\n', while passing 't' will return '\t'.
 *  Passing any other character will simply return the same character unchanged.
 *
 *  Currently escapes: \\a, \\b, \\r, \\n, \\t, \\v, \\0
 *
 *  @param sy The character to convert.
 *  @return The escaped equivalent of the input character, or the original character if it has no equivalent.
 */
wchar_t wescape(wchar_t sy) {
    switch (sy) {
    case L'a': return L'\a';
    case L'b': return L'\b';
    case L'r': return L'\r';
    case L'n': return L'\n';
    case L't': return L'\t';
    case L'v': return L'\v';
    case L'0': return L'\0';
    default: return sy;
    }
}

/**
 *  @brief Converts a given character to its escaped equivalent.
 *
 *  This method takes a single character and returns its escaped equivalent, if it exists.
 *  For example, passing 'n' will return '\n', while passing 't' will return '\t'.
 *  Passing any other character will simply return the same character unchanged.
 *
 *  Currently represents: \\a, \\b, \\r, \\n, \\t, \\v, \\0
 *
 *  @param sy The character to convert.
 *  @return The escaped equivalent of the input character, or the original character if it has no equivalent.
 */
std::wstring wrepr(wchar_t sy) {
    switch (sy) {
    case L'\a': return L"\\a";
    case L'\b': return L"\\b";
    case L'\r': return L"\\r";
    case L'\n': return L"\\n";
    case L'\t': return L"\\t";
    case L'\v': return L"\\v";
    case L'\0': return L"\\0";
    default: return std::wstring{ sy };
    }
}

/**
 *  @brief Converts a null-terminated character array to a std::wstring.
 *
 *  This method takes a null-terminated character array and converts it to a std::wstring.
 *  The resulting string is constructed using the standard library's std::wstring constructor that takes a pointer to a null-terminated character array.
 *
 *  @param input The null-terminated character array to convert.
 *  @return The converted std::wstring.
 */
std::wstring to_wstring(const char* input) {
    return std::wstring(input, input + strlen(input));
}

/**
 *  @brief Converts a given string to uppercase.
 *
 *  This method takes a std::wstring and converts it to uppercase using the standard library's std::transform algorithm with std::towupper as the transformation function.
 *  The resulting string is constructed using the standard library's std::wstring constructor that takes a range of characters.
 *
 *  @param input The std::wstring to convert.
 *  @return The converted std::wstring.
 */
std::wstring to_upper(const std::wstring& input) {
    std::wstring result = input;
    std::transform(result.begin(), result.end(), result.begin(), [](wchar_t c) { return std::towupper(c); });
    return result;
}

/**
 *  @brief Converts a given string to lowercase.
 *
 *  This method takes a std::wstring and converts it to lowercase using the standard library's std::transform algorithm with std::towlower as the transformation function.
 *  The resulting string is constructed using the standard library's std::wstring constructor that takes a range of characters.
 *
 *  @param input The std::wstring to convert.
 *  @return The converted std::wstring.
 */
std::wstring to_lower(const std::wstring& input) {
    std::wstring result = input;
    std::transform(result.begin(), result.end(), result.begin(), [](wchar_t c) { return std::towlower(c); });
    return result;
}

/**
 *  @brief Get build flags.
 *
 *  This method returns build flags that this interpreter was built with
 *
 *  @return Build flags as a string.
 */
std::string bflags() {
    std::stringstream wss;
    wss << "[";
    wss << sizeof(cell_t) << "b";
#ifdef PROFILER
    wss << " " PROFILER;
#endif
#ifdef DEBUGGER
    wss << " " DEBUGGER;
#endif
    wss << "]";
    return wss.str();
}

/**
 *  @brief Cast string to specified int type.
 *
 *  Cast string to int, or throw if operation failed.
 *  Will enter undefined behavior if string is not null terminated.
 *
 *  @throws std::invalid_argument Not a number is passed.
 *  @return Numeric output.
 */
template <>
short int to_numeric<short int>(const std::wstring_view& wsv) {
    wchar_t* end;
    long value = std::wcstol(wsv.data(), &end, 10);

    if (*end != L'\0') {
        throw std::invalid_argument("cast failed");
    }
    return static_cast<short int>(value);
}

/**
 *  @brief Cast string to specified int type.
 *
 *  Cast string to int, or throw if operation failed.
 *  Will enter undefined behavior if string is not null terminated.
 *
 *  @throws std::invalid_argument Not a number is passed.
 *  @return Numeric output.
 */
template <>
int to_numeric<int>(const std::wstring_view& wsv) {
    wchar_t* end;
    long value = std::wcstol(wsv.data(), &end, 10);

    if (*end != L'\0') {
        throw std::invalid_argument("cast failed");
    }
    return static_cast<int>(value);
}

/**
 *  @brief Cast string to specified int type.
 *
 *  Cast string to int, or throw if operation failed.
 *  Will enter undefined behavior if string is not null terminated.
 *
 *  @throws std::invalid_argument Not a number is passed.
 *  @return Numeric output.
 */
template <>
long int to_numeric<long int>(const std::wstring_view& wsv) {
    wchar_t* end;
    long value = std::wcstol(wsv.data(), &end, 10);

    if (*end != L'\0') {
        throw std::invalid_argument("cast failed");
    }
    return value;
}

/**
 *  @brief Cast string to specified int type.
 *
 *  Cast string to int, or throw if operation failed.
 *  Will enter undefined behavior if string is not null terminated.
 *
 *  @throws std::invalid_argument Not a number is passed.
 *  @return Numeric output.
 */
template <>
long long to_numeric<long long>(const std::wstring_view& wsv) {
    wchar_t* end;
    long long value = std::wcstoll(wsv.data(), &end, 10);

    if (*end != L'\0') {
        throw std::invalid_argument("cast failed");
    }
    return value;
}

/**
 *  @brief Cast string to specified int type.
 *
 *  Cast string to int, or throw if operation failed.
 *  Will enter undefined behavior if string is not null terminated.
 *
 *  @throws std::invalid_argument Not a number is passed.
 *  @return Numeric output.
 */
template <>
unsigned long long to_numeric<unsigned long long>(const std::wstring_view& wsv) {
    wchar_t* end;
    unsigned long long value = std::wcstoull(wsv.data(), &end, 10);

    if (*end != L'\0') {
        throw std::invalid_argument("cast failed");
    }
    return value;
}

/**
 *  @brief Cast string to specified int type.
 *
 *  Cast string to int, or throw if operation failed.
 *  Will enter undefined behavior if string is not null terminated.
 *
 *  @throws std::invalid_argument Not a number is passed.
 *  @return Numeric output.
 */
template <>
unsigned long to_numeric<unsigned long>(const std::wstring_view& wsv) {
    wchar_t* end;
    unsigned long value = std::wcstoul(wsv.data(), &end, 10);

    if (*end != L'\0') {
        throw std::invalid_argument("cast failed");
    }
    return value;
}
