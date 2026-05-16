#pragma once
#include <deque>
#include <stack>
#include <string>
#include <unordered_map>

#include "except.h"
#include "reg.h"
#include "util.h"

using Regmap = std::unordered_map<std::wstring, Register, wstring_hash, std::equal_to<>>;
using Cellstack = std::stack<cell_t>;
using Deqstack = std::deque<cell_t>;

/**
 *  @brief Frame class for BASS Interpreter.
 *
 *  A class containing current register values and stack values.
 */
class Frame {
    Regmap local;
    Cellstack stack;
    size_t prog;

public:
    Frame(size_t prog = 0) : prog(prog) {
        local = {
            {L"AX", Register(L"AX")},
            {L"BX", Register(L"BX")},
            {L"CX", Register(L"CX")},
            {L"DX", Register(L"DX")},
            {L"EX", Register(L"EX")},
            {L"FX", Register(L"FX")},
            {L"GX", Register(L"GX")},
            {L"HX", Register(L"HX")},
            {L"CR", Register(L"CR")},
            {L"FR", Register(L"FR")},
            {L"CE", Register(L"CE")},
            {L"OF", Register(L"OF")},
            {L"NL", Register(L"NL")}
        };
    }

    Frame(const Frame& frame, size_t prog) : prog(prog) {
        for (auto& r : frame.local) local.insert({ r.first, Register(r.second) });
    }

    Frame(const Frame& frame, size_t prog, const Deqstack& stk) : prog(prog), stack(stk) {
        for (auto& r : frame.local) local.insert({ r.first, Register(r.second) });
    }

    cell_t pop();
    cell_t top();
    size_t size();
    void push(cell_t v);

    size_t& pc();

    const Regmap& reg_view() const;
    const Cellstack& stk_view() const;

    Register* operator[](const std::wstring_view& reg);
    Register& operator[](const wchar_t* reg);
};

/**
 *  @brief Stack access violation.
 *
 *  Detailed exception description:
 *  - E0601: Generic stack exception.
 *  - E0602: Tried to pop empty stack.
 *  - E0603: Tried to read top of an empty stack.
 */
class StackException : public GenericException {
public:
    explicit StackException(const std::wstring& desc, unsigned code = 601u) : GenericException(code) {
        std::wstringstream ss;
        ss << "Operation corrupted cell stack (" << desc << ")";
        message = ss.str();
    }

    const char* what() const noexcept override { return "Stack corruption"; }
};

/**
 *  @brief Frame stack access violation.
 *
 *  Detailed exception description:
 *  - E0701: Generic frame stack exception.
 *  - E0702: Frame stack depth exceeded.
 *  - E0703: Frame stack depth exceeded.
 *  - E0704: Tried to pop main frame.
 */
class FrameStackException : public GenericException {
public:
    explicit FrameStackException(const std::wstring& desc, unsigned code = 701u) : GenericException(code) {
        std::wstringstream ss;
        ss << "Operation corrupted frame stack (" << desc << ")";
        message = ss.str();
    }

    const char* what() const noexcept override { return "Frame stack corruption"; }
};