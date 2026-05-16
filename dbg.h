#pragma once

#include <string>

class LASMInterpreter;

using Line = unsigned long long;

class LASMDebugger {
    LASMInterpreter* intr = 0;

public:
    static LASMDebugger& get() {
        static LASMDebugger instance;
        return instance;
    }

    static void init(LASMInterpreter* o) {
        LASMDebugger::get().intr = o;
    }

private:
    LASMDebugger() {}

public:
    LASMDebugger(LASMDebugger const&) = delete;
    void operator=(LASMDebugger const&) = delete;

    static bool show_operator();
    static void show_mem();
    static void show_reg();
    static void show_expr();
    static std::wstring take_command(const std::wstring& prompt);
    static Line source_around(Line p, Line c, int a = 5);
    static size_t mem_around(size_t p, int a = 5);
};