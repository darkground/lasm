#pragma once
#include <exception>
#include <sstream>
#include <string>

#include "token.h"

class GenericException : public std::exception {
protected:
    unsigned code;
    std::wstring message;

    GenericException(unsigned code) : message(), code(code) {}
    GenericException(const std::wstring& msg, unsigned code) : message(msg), code(code) {}

public:

    unsigned get_code() const { return code; }
    const wchar_t* wwhat() const noexcept { return message.c_str(); }
    virtual const char* what() const noexcept { return "Generic exception."; }
};

/**
 *  Program does not know about this operation.
 *
 *  Detailed exception description:
 *  - E0001: Generic unknown operation.
 */
class UnknownOperation : public GenericException {
    std::wstring op;

public:
    explicit UnknownOperation(const std::wstring& op)
        : op(op), GenericException(L"Not a known operator", 1u) {
    }

    const char* what() const noexcept override { return "Not a known operator."; }
};

/**
 *  @brief Program did not expect this token.
 *
 *  Detailed exception description:
 *  - E0101: Generic unexpected token.
 *  - E0102: Expected a STRING.
 *  - E0103: Expected a REGISTER.
 *  - E0104: Expected a LABEL.
 *  - E0105: Expected a SOURCE.
 *  - E0106: Expected a DESTINATION.
 *  - E0107: Expected an INTEGER.
 *  - E0108: Expected an INTERRUPT.
 *  - E0109: Expected a DATAWORD.
 */
class UnexpectedToken : public GenericException {
    const Token& tk;

public:
    explicit UnexpectedToken(const std::wstring& desc, const Token& tk, unsigned code = 101u) : tk(tk), GenericException(code) {
        std::wstringstream ss;
        ss << "Operation received unexpected token '" << tk.str << "' (" << desc << ")";
        message = ss.str();
    }

    const char* what() const noexcept override { return "Operation got unexpected argument."; }
};

/**
 *  @brief Tokenization failure.
 *
 *  Detailed exception description:
 *  - E0151: Generic tokenization failure.
 *  - E0152: Empty label.
 *  - E0153: EOF on string read.
 *  - E0154: EOF on char read.
 *  - E0155: EOF on char read.
 *  - E0156: EOF on escape.
 */
class InvalidToken : public GenericException {
    std::wstring desc;

public:
    explicit InvalidToken(const std::wstring& desc, const int line, const int column, unsigned code = 151u) : desc(desc), GenericException(code) {
        std::wstringstream ss;
        ss << "Invalid token on line " << line << ", column " << column << " (" << desc << ")";
        message = ss.str();
    }

    const char* what() const noexcept override { return "Token is invalid."; }
};

/**
 *  @brief Arguments do not satisfy the operation.
 *
 *  Detailed exception description:
 *  - E0201: Generic invalid arguments.
 *  - E0202: Range error.
 *  - E0203: Zero division.
 *  - E0204: Excepted value above zero.
*/
class InvalidArgument : public GenericException {
    std::wstring arg;

public:
    explicit InvalidArgument(const std::wstring& desc, const std::wstring& arg, unsigned code = 201u) : arg(arg), GenericException(code) {
        std::wstringstream ss;
        ss << "Invalid argument '" << arg << "' (" << desc << ")";
        message = ss.str();
    }

    const char* what() const noexcept override { return "Operation got unexpected argument."; }
};

/**
 *  @brief Operation violated a security policy.
 *
 *  Detailed exception description:
 *  - E0301: Generic security violation.
 *  - E0302: Attempt to write to filesystem while in read-only mode.
 */
class SecurityViolation : public GenericException {
public:
    explicit SecurityViolation(const std::wstring& desc, unsigned code = 301u) : GenericException(code) {
        std::wstringstream ss;
        ss << "Operation violated security policy (" << desc << ")";
        message = ss.str();
    }

    const char* what() const noexcept override { return "Operation cannot be complete."; }
};