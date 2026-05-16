#pragma once
#include <string>

/**
 *  @brief Token class.
 *
 *  Token represents a formatted substring of input stream.
 *  It is used by operations.
 */
struct Token {
    const static Token nulltk;

    std::wstring str;
    int line;
    int col;

    Token(std::wstring wstr, int l, int c) : str(wstr), line(l), col(c) {}
};
