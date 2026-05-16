#pragma once
#include <atomic>
#include <chrono>
#include <csignal>
#include <cstring>
#include <optional>
#include <random>
#include <stack>
#include <unordered_map>

#include "build.h"
#include "except.h"
#include "frame.h"
#include "memory.h"
#include "reg.h"
#include "token.h"
#include "util.h"
#ifdef DEBUGGER
#include "dbg.h"
#endif

class BASSInterpreter;

using Operation = int(*)(BASSInterpreter*);
using Interrupt = int(*)(BASSInterpreter*);
using Expression = cell_t(*)(BASSInterpreter*);

using Exprmap = std::unordered_map<std::wstring, Expression, wstring_hash, std::equal_to<>>;
using Opmap = std::unordered_map<std::wstring, Operation, wstring_hash, std::equal_to<>>;
using Labmap = std::unordered_map<std::wstring, size_t, wstring_hash, std::equal_to<>>;
using Intmap = std::unordered_map<size_t, Interrupt>;

#ifdef PROFILER
using ProfCallmap = std::unordered_map<std::wstring, unsigned long long>;
using ProfTimemap = std::unordered_map<std::wstring, size_t>;
#endif

#ifdef DEBUGGER
using LineMap = std::map<Line, std::wstring>;
#endif

/**
 *  @brief Bad Assembly Interpreter primary class.
 *
 *  This class reads user-written code and executes operations based on input.
 *  User may interact with embedded memory, registers and expressions using interrupts and operations.
 */
class BASSInterpreter {
private:
    inline static std::atomic<bool> sigint_recv{ false };

    ExecutionOptions& opts;
    std::wistream& input;
    std::vector<Token> tokens;
    std::wstring current_token;
    Token* op = 0;

    wchar_t buf_ch = 0;
    int buf_line = 1;
    int buf_col = 1;
    int buf_ops = 0;
    size_t prog = 0;

    long long rseed = std::chrono::steady_clock::now().time_since_epoch().count();
    std::chrono::system_clock::time_point start = std::chrono::system_clock::now();
    std::mt19937 rengine;

    Opmap& opset;
    Labmap labels;
    Memory memory;
    std::stack<Frame> frames;

#ifdef PROFILER
    ProfTimemap prof_time;
    ProfCallmap prof_calls;
#endif

#ifdef DEBUGGER
    LineMap file;
#endif

    static void siginth(int s);
    std::wistream& buf_get();
    bool buf_peek();
    bool buf_is_ws();
    bool buf_is_nl();

public:
    const ExecutionOptions& options() const { return opts; };
    Frame& frame() { return frames.top(); };
    Memory& mem() { return memory; };
    size_t& pc() { return prog; };

    std::mt19937& get_rng() { return rengine; };
    long long get_seed() const { return rseed; };
    void set_seed(long long seed) { rengine.seed(static_cast<unsigned int>(seed)); };

    const Token& curr() const;
    const Token& prev(int offs = 0) const;

    void tokenize();
    Token* next() noexcept;
    Operation* next_op() noexcept;
    Register* next_reg() noexcept;
    cell_t* next_dest() noexcept;
    std::optional<cell_t> next_src() noexcept;
    std::optional<size_t> next_label() noexcept;
    std::optional<cell_t> next_int() noexcept;

    Token& next_t();
    Operation& next_op_t();
    Register& next_reg_t();
    cell_t& next_dest_t();
    cell_t next_src_t();
    size_t next_label_t();
    cell_t next_int_t();

    Frame& push_frame();
    Frame& push_frame(const Deqstack& stack);
    Frame pop_frame();

    int perror(GenericException& e) const;
    int perror(std::exception& e) const;
    void dump(const std::wstring detail = L"") const;
    int execute();

#ifdef DEBUGGER
    friend class BASSDebugger;
#endif

    /**
     *  @brief Construct new BASS Interpreter with given execution options and input.
     *
     *  @param input Program input.
     *  @param opts Program execution options.
     */
    explicit BASSInterpreter(std::wistream& input, ExecutionOptions& opts)
        : opts(opts), opset(operations), input(input), memory(opts.memory), rengine(static_cast<unsigned int>(rseed)) {
#ifdef DEBUGGER
        BASSDebugger::init(this);
#endif
        std::signal(SIGINT, BASSInterpreter::siginth);
    }

    static Opmap operations;
    static Intmap interrupts;
    static Exprmap expressions;
};