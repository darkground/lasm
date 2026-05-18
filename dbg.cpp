#include "build.h"

#include <iostream>
#include <limits>
#include <map>

#include "dbg.h"
#include "engine.h"

const Line SRC_AROUND = 10;
const size_t MEM_AROUND = 10;
const Line MEM_SRC_AROUND = 1;

/**
 *  @brief Show debug view around operator.
 *  @returns If debug should end.
 */
bool LASMDebugger::show_operator() {
    auto& intr = LASMDebugger::get().intr;
    const Token& tk = intr->curr();
    Line init_line = tk.line;
    Line border = intr->file.size() > SRC_AROUND ? intr->file.size() - SRC_AROUND - 1 : SRC_AROUND;
    std::wstring cmd;
    while (true) {
        std::wcout << "\033[2J\033[1;1H";
        std::wcout << "-- LASM Debugger: Source -------------------------------------- " << intr->prog << "P @ " << tk.line << "L, " << tk.col << "C" << std::endl;
        source_around(init_line, tk.line, SRC_AROUND);
        std::wcout << "-- [Enter] Advance / [?] for help ---------------------------- " << std::endl;

        cmd = take_command(L"debug/source: ");
        if (cmd == L"exit" || cmd.starts_with(L'q')) return true;
        else if (cmd.starts_with(L'w')) {
            Line off = 1;
            if (cmd.size() > 1) try {
                off = to_numeric<Line>(cmd.substr(1));
            }
            catch (std::invalid_argument&) {}
            off = off > init_line ? init_line : off;
            init_line = std::clamp(init_line - off, Line(1), intr->file.size());
        }
        else if (cmd.starts_with(L's')) {
            Line off = 1;
            if (cmd.size() > 1) try {
                off = to_numeric<Line>(cmd.substr(1));
            }
            catch (std::invalid_argument&) {}
            init_line = std::clamp(init_line + off, Line(1), intr->file.size());
        }
        else if (cmd.starts_with(L'g')) {
            if (cmd.size() > 1) try {
                init_line = std::clamp(
                    to_numeric<Line>(cmd.substr(1)),
                    Line(1), intr->file.size());
            }
            catch (std::invalid_argument&) {}
            else init_line = tk.line;
        }
        else if (cmd.starts_with(L'm')) {
            show_mem();
        }
        else if (cmd.starts_with(L'r')) {
            show_reg();
        }
        else if (cmd.starts_with(L'e')) {
            show_expr();
        }
        else if (cmd == L"help" || cmd == L"?") {
            std::wcout
                << L"\033[2J\033[1;1H"
                << L"-- LASM Debugger - Source viewer: help --" << std::endl
                << L" q / exit - exit debugging" << std::endl
                << L" w / w<number> - go up 1 line or specified number of lines" << std::endl
                << L" s / s<number> - go down 1 line or specified numbers of lines" << std::endl
                << L" g / g<number> - go to the program pointer or specified line number" << std::endl
                << L" m - enter memory viewer" << std::endl
                << L" r - enter registry viewer" << std::endl
                << L" e - enter expression viewer" << std::endl
                << L" ? / help - show this" << std::endl
                << L"Press enter to continue..." << std::endl;
            std::wcin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else return false;
    }
}

/**
 *  @brief Show debug view around memory point.
 */
void LASMDebugger::show_mem() {
    auto& intr = LASMDebugger::get().intr;
    const Token& tk = intr->curr();
    size_t init_line = std::min(intr->memory.size(), intr->memory.ldata());
    size_t border = intr->memory.size() > MEM_AROUND ? intr->memory.size() - MEM_AROUND - 1 : MEM_AROUND;
    std::wstring cmd;
    while (true) {
        std::wcout << "\033[2J\033[1;1H";
        std::wcout << "-- LASM Debugger: Source -------------------------------------- " << intr->prog << "P @ " << tk.line << "L, " << tk.col << "C" << std::endl;
        source_around(tk.line, tk.line, MEM_SRC_AROUND);
        std::wcout << "-- LASM Debugger: Memory -------------------------------------- " << init_line << " / " << intr->memory.size() << "S" << std::endl;
        mem_around(init_line, MEM_AROUND);
        std::wcout << "-- [q] Back to source / [?] for help ---------------------- " << std::endl;

        cmd = take_command(L"debug/memory: ");
        if (cmd == L"exit" || cmd.starts_with(L'q')) return;
        else if (cmd.starts_with(L'w')) {
            size_t off = 1;
            if (cmd.size() > 1) try {
                off = to_numeric<size_t>(cmd.substr(1));
            }
            catch (std::invalid_argument&) {}
            off = off > init_line ? init_line : off;
            init_line = std::clamp(init_line - off, size_t(0), intr->memory.size() - 1);
        }
        else if (cmd.starts_with(L's')) {
            size_t off = 1;
            if (cmd.size() > 1) try {
                off = to_numeric<size_t>(cmd.substr(1));
            }
            catch (std::invalid_argument&) {}
            init_line = std::clamp(init_line + off, size_t(0), intr->memory.size() - 1);
        }
        else if (cmd.starts_with(L'g')) {
            if (cmd.size() > 1) try {
                init_line = std::clamp(
                    to_numeric<size_t>(cmd.substr(1)),
                    size_t(0), intr->memory.size() - 1);
            }
            catch (std::invalid_argument&) {}
            else init_line = MEM_AROUND;
        }
        else if (cmd == L"help" || cmd == L"?") {
            std::wcout
                << L"\033[2J\033[1;1H"
                << L"-- LASM Debugger - Memory viewer: help --" << std::endl
                << L" q / exit - exit this viewer" << std::endl
                << L" w / w<number> - go up 1 cell or specified numbers of cells" << std::endl
                << L" s / s<number> - go down 1 cell or specified numbers of cells" << std::endl
                << L" g / g<number> - go to start of memory or specified number in memory" << std::endl
                << L" ? / help - show this" << std::endl
                << L"Press enter to continue..." << std::endl;
            std::wcin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

/**
 *  @brief Show debug register view.
 */
void LASMDebugger::show_reg() {
    auto& intr = LASMDebugger::get().intr;
    const Token& tk = intr->curr();
    std::deque<Frame> frames;
    while (!intr->frames.empty()) {
        frames.push_front(intr->frames.top());
        intr->frames.pop();
    }
    for (auto& f : frames) intr->frames.push(f);
    size_t frame = frames.size() - 1;
    std::wstring cmd;
    while (true) {
        std::wcout << "\033[2J\033[1;1H";
        std::wcout << "-- LASM Debugger: Source -------------------------------------- " << intr->prog << "P @ " << tk.line << "L, " << tk.col << "C" << std::endl;
        source_around(tk.line, tk.line, MEM_SRC_AROUND);
        std::wcout << "-- LASM Debugger: Register viewer ----------------------------- " << (frame + 1) << " / " << frames.size() << "F" << std::endl;
        Frame& f = frames[frame];
        for (auto& rv : f.reg_view()) {
            std::wcout << "{" << rv.second.name() << "} | ";
            cell_t prev = rv.second.read();
            std::wcout << std::setw(8) << std::left << prev << std::right << std::endl;
        }
        std::wcout << "-- [q] Back to source / [?] for help -------------------------- " << std::endl;

        cmd = take_command(L"debug/reg: ");
        if (cmd == L"exit" || cmd.starts_with(L'q')) return;
        else if (cmd.starts_with(L'w')) {
            size_t off = 1;
            if (cmd.size() > 1) try {
                off = to_numeric<size_t>(cmd.substr(1));
            }
            catch (std::invalid_argument&) {}
            off = off > frame ? frame : off;
            frame = std::clamp(frame - off, size_t(0), frames.size() - 1);
        }
        else if (cmd.starts_with(L's')) {
            size_t off = 1;
            if (cmd.size() > 1) try {
                off = to_numeric<size_t>(cmd.substr(1));
            }
            catch (std::invalid_argument&) {}
            frame = std::clamp(frame + off, size_t(0), frames.size() - 1);
        }
        else if (cmd.starts_with(L'g')) {
            if (cmd.size() > 1) try {
                frame = std::clamp(
                    to_numeric<size_t>(cmd.substr(1)),
                    size_t(0), frames.size() - 1);
            }
            catch (std::invalid_argument&) {}
            else frame = 0;
        }
        else if (cmd == L"help" || cmd == L"?") {
            std::wcout
                << L"\033[2J\033[1;1H"
                << L"-- LASM Debugger - Registry viewer: help --" << std::endl
                << L" q / exit - exit this viewer" << std::endl
                << L" w / w<number> - go up 1 frame or specified numbers of frame" << std::endl
                << L" s / s<number> - go down 1 frame or specified numbers of frame" << std::endl
                << L" g / g<number> - go to the top frame or specified frame" << std::endl
                << L" ? / help - show this" << std::endl
                << L"Press enter to continue..." << std::endl;
            std::wcin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

/**
 *  @brief Show debug expression view.
 */
void LASMDebugger::show_expr() {
    auto& intr = LASMDebugger::get().intr;
    const Token& tk = intr->curr();
    std::wstring cmd;
    while (true) {
        std::wcout << "\033[2J\033[1;1H";
        std::wcout << "-- LASM Debugger: Source -------------------------------------- " << intr->prog << "P @ " << tk.line << "L, " << tk.col << "C" << std::endl;
        source_around(tk.line, tk.line, MEM_SRC_AROUND);
        std::wcout << "-- LASM Debugger: Expression viewer --------------------------- " << (intr->expressions.size() + 1) << "S" << std::endl;
        for (auto& ex : intr->expressions) {
            std::wcout << "{" << ex.first << "} | ";
            try {
                std::wcout << ex.second(intr);
            }
            catch (std::exception&) {
                std::wcout << "<error>";
            }
            std::wcout << std::endl;
        }
        std::wcout << "-- [q] Back to source ----------------------------------------- " << std::endl;

        cmd = take_command(L"debug/expr: ");
        if (cmd == L"exit" || cmd.starts_with(L'q')) return;
    }
}

/**
 *  @brief Show debug expression view.
 *  @param prompt User input prompt.
 *  @returns User input.
 */
std::wstring LASMDebugger::take_command(const std::wstring& prompt) {
    std::wcout << prompt;
    std::wstring in;
    std::getline(std::wcin, in);
    return in;
}

/**
 *  @brief Show debug source view around an anchor.
 *  @param l Currently viewing line.
 *  @param c Currently executing line.
 *  @param a How much to show around viewing line.
 */
void LASMDebugger::source_around(Line l, Line c, int a) {
    auto& intr = LASMDebugger::get().intr;
    Line s = intr->file.size();
    Line top = l > a ? l - a : 1;
    Line bottom = l + a <= s ? l + a : s;

    if (l <= a) {
        bottom = bottom + a - l + 1 > s ? s : bottom + a - l + 1;
    } else if ((s - l) < a) {
        top = (a - s + l) > top ? 1 : top - (a - s + l);
    }
    
    Line digits = static_cast<Line>(log10(bottom)) + 1;

    for (Line idx = top; idx <= bottom; idx++) {
        std::wcout << std::setw(digits) << idx;
        if (idx == l) std::wcout << " :";
        else std::wcout << "  ";
        if (idx == c) std::wcout << "> ";
        else std::wcout << "| ";
        std::wcout << intr->file[idx] << std::endl;
    }
}

/**
 *  @brief Show debug memory view around a specified point.
 *  @param p Currently viewing point.
 *  @param a How much to show around viewing point.
 */
void LASMDebugger::mem_around(size_t p, int a) {
    auto& intr = LASMDebugger::get().intr;
    size_t s = intr->memory.size();
    size_t top = p > a ? p - a : 0;
    size_t bottom = p + a <= s ? p + a : s;
    
    if (p <= a) {
        bottom = bottom + a - p + 1 > s ? s : bottom + a - p + 1;
    } else if ((s - p) < a) {
        top = (a - s + p) > top ? 1 : top - (a - s + p);
    }

    size_t digits = static_cast<size_t>(log10(bottom)) + 1;

    for (size_t idx = top; idx < bottom; idx++) {
        std::wcout << std::setw(digits) << std::setfill(L'0') << idx;
        if (idx == p) std::wcout << " :";
        else std::wcout << "  ";
        auto& x = intr->memory[idx];
        cell_t prev = intr->memory[idx];
        wchar_t wc = (wchar_t)prev;
        std::wcout << "| " << std::setw(8) << std::setfill(L' ') << std::left << prev << std::right << " '" << wrepr(wc) << "'" << std::endl;
    }
}
