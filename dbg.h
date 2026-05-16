#pragma once

#include <string>

class BASSInterpreter;

using Line = unsigned long long;

/**
 *  @brief Debugger class for BASS Interpreter.
 *
 *  This class is included if build flag debugger is enabled.
 */
class BASSDebugger {
    BASSInterpreter* intr = 0;

public:
    static BASSDebugger& get() {
        static BASSDebugger instance;
        return instance;
    }

    static void init(BASSInterpreter* o) {
        BASSDebugger::get().intr = o;
    }

private:
    BASSDebugger() {}

public:
    BASSDebugger(BASSDebugger const&) = delete;
    void operator=(BASSDebugger const&) = delete;

    static bool show_operator();
    static void show_mem();
    static void show_reg();
    static void show_expr();
    static std::wstring take_command(const std::wstring& prompt);
    static Line source_around(Line p, Line c, int a = 5);
    static size_t mem_around(size_t p, int a = 5);
};