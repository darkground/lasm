#include "build.h"

#ifdef DEBUGGER
#include <iostream>
#include <limits>
#include <map>

#include "dbg.h"
#include "bass.h"

const Line SRC_AROUND = 10;
const size_t MEM_AROUND = 10;
const Line MEM_SRC_AROUND = 1;

/**
 *  @brief Show debug view around operator.
 *  @returns If debug should end.
 */
bool BASSDebugger::show_operator() {
    auto& intr = BASSDebugger::get().intr;
    const Token& tk = intr->curr();
    Line init_line = tk.line;
    Line border = intr->file.size() > SRC_AROUND ? intr->file.size() - SRC_AROUND - 1 : SRC_AROUND;
    std::wstring cmd;
    while (true) {
        std::wcout << "\033[2J\033[1;1H";
        std::wcout << "-- BASS Debugger: Source -------------------------------------- " << intr->prog << "P @ " << tk.line << "L, " << tk.col << "C" << std::endl;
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
                << L"-- BASS Debugger - Source viewer: help --" << std::endl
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
void BASSDebugger::show_mem() {
    auto& intr = BASSDebugger::get().intr;
    const Token& tk = intr->curr();
    size_t init_line = std::min(intr->memory.size(), intr->memory.ldata());
    size_t border = intr->memory.size() > MEM_AROUND ? intr->memory.size() - MEM_AROUND - 1 : MEM_AROUND;
    std::wstring cmd;
    while (true) {
        std::wcout << "\033[2J\033[1;1H";
        std::wcout << "-- BASS Debugger: Source -------------------------------------- " << intr->prog << "P @ " << tk.line << "L, " << tk.col << "C" << std::endl;
        source_around(tk.line, tk.line, MEM_SRC_AROUND);
        std::wcout << "-- BASS Debugger: Memory -------------------------------------- " << init_line << " / " << intr->memory.size() << "S" << std::endl;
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
                << L"-- BASS Debugger - Memory viewer: help --" << std::endl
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
void BASSDebugger::show_reg() {
    auto& intr = BASSDebugger::get().intr;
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
        std::wcout << "-- BASS Debugger: Source -------------------------------------- " << intr->prog << "P @ " << tk.line << "L, " << tk.col << "C" << std::endl;
        source_around(tk.line, tk.line, MEM_SRC_AROUND);
        std::wcout << "-- BASS Debugger: Register viewer ----------------------------- " << (frame + 1) << " / " << frames.size() << "F" << std::endl;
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
                << L"-- BASS Debugger - Registry viewer: help --" << std::endl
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
void BASSDebugger::show_expr() {
    auto& intr = BASSDebugger::get().intr;
    const Token& tk = intr->curr();
    std::wstring cmd;
    while (true) {
        std::wcout << "\033[2J\033[1;1H";
        std::wcout << "-- BASS Debugger: Source -------------------------------------- " << intr->prog << "P @ " << tk.line << "L, " << tk.col << "C" << std::endl;
        source_around(tk.line, tk.line, MEM_SRC_AROUND);
        std::wcout << "-- BASS Debugger: Expression viewer --------------------------- " << (intr->expressions.size() + 1) << "S" << std::endl;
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
std::wstring BASSDebugger::take_command(const std::wstring& prompt) {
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
 *  @returns Clamped line view.
 */
Line BASSDebugger::source_around(Line l, Line c, int a) {
    auto& intr = BASSDebugger::get().intr;
    Line border = intr->file.size() > a ? intr->file.size() - a : a;
    Line anchor = std::clamp(l, static_cast<Line>(a) + 1, border);
    Line max = std::clamp(anchor + a + 1, Line(0), static_cast<Line>(intr->file.size()));
    Line digits = static_cast<Line>(log10(max)) + 1;
    for (Line idx = anchor - a; idx <= max; idx++) {
        std::wcout << std::setw(digits) << idx;
        if (idx == l) std::wcout << " :";
        else std::wcout << "  ";
        if (idx == c) std::wcout << "> ";
        else std::wcout << "| ";
        std::wcout << intr->file[idx] << std::endl;
    }
    return anchor;
}

/**
 *  @brief Show debug memory view around a specified point.
 *  @param p Currently viewing point.
 *  @param a How much to show around viewing point.
 *  @returns Clamped point view.
 */
size_t BASSDebugger::mem_around(size_t p, int a) {
    auto& intr = BASSDebugger::get().intr;
    size_t border = intr->memory.size() > a ? intr->memory.size() - a : a;
    size_t anchor = std::clamp(p, static_cast<size_t>(a), border);
    size_t max = std::clamp(anchor + a + 1, size_t(0), intr->memory.size());
    size_t digits = static_cast<size_t>(log10(max)) + 1;
    for (size_t idx = anchor - a; idx < max; idx++) {
        std::wcout << std::setw(digits) << std::setfill(L'0') << idx;
        if (idx == p) std::wcout << " :";
        else std::wcout << "  ";
        auto& x = intr->memory[idx];
        cell_t prev = intr->memory[idx];
        wchar_t wc = (wchar_t)prev;
        std::wcout << "| " << std::setw(8) << std::setfill(L' ') << std::left << prev << std::right << " '" << wrepr(wc) << "'" << std::endl;
    }
    return anchor;
}

#endif