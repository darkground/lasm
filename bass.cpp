#include "bass.h"

#include "expr.h"
#include "ints.h"
#include "ops.h"

void BASSInterpreter::siginth(int) {
    sigint_recv.store(true);
}

#pragma region BUFFER_MANIP
/*
 *  Buffer manipulation functions
 */

 /**
  *  @brief Read one symbol and remove it from input buffer, advance line and columns.
  *
  *  Read symbol will be placed in `buf_ch`.
  *  Input stream is returned for convenience of EOF checking.
  *
  *  @returns Input stream.
  */
std::wistream& BASSInterpreter::buf_get() {
    input.get(buf_ch);
    if (buf_ch == L'\\') {
        if (!input.get(buf_ch)) throw InvalidToken(L"EOF on escape", buf_line, buf_col, 156u);
        buf_ch = wescape(buf_ch);
    }
    else if (buf_ch == L'\n' || buf_ch == L'\r') {
        buf_line++;
        buf_col = 0;
        buf_ops = 0;
    }
    buf_col++;
    return input;
}

/**
 *  @brief Peek one symbol from input buffer.
 *
 *  Read symbol will be placed in `buf_ch`.
 *
 *  @returns EOF state.
 */
bool BASSInterpreter::buf_peek() {
    auto x = input.peek();
    if (x == std::wistream::traits_type::eof()) return false;
    buf_ch = static_cast<wchar_t>(x);
    return true;
}

/**
 *  @brief Check if current buffer symbol `buf_ch` is a whitespace.
 *
 *  Currently checks if `buf_ch` is a `\t` or ` `
 *
 *  @returns Check result.
 */
bool BASSInterpreter::buf_is_ws() {
    return buf_ch == L'\t' || buf_ch == L' ';
}

/**
 *  @brief Check if current buffer symbol `buf_ch` is a newline.
 *
 *  Currently checks if `buf_ch` is a `\n` or `\r`
 *
 *  @returns Check result.
 */
bool BASSInterpreter::buf_is_nl() {
    return buf_ch == L'\n' || buf_ch == L'\r';
}

/**
 *  @brief Tokenize input stream into tokens for operation usage.
 *
 *  This function consumes input stream, tokenizing it.
 */
void BASSInterpreter::tokenize() {
#ifdef DEBUGGER
    std::wstring line_ws;
    int line_count = 1;
    while (std::getline(input, line_ws)) {
        file[line_count] = line_ws;
        line_count++;
    }
    input.clear();
    input.seekg(0);
#endif
    int ln = 1, cl = 1;
    while (buf_peek()) {
        ln = buf_line, cl = buf_col;
        if (buf_ch == L';') { // Comment section
            while (buf_get()) if (buf_is_nl()) break;
        }
        else if (buf_ch == L':') { // Label
            buf_get();
            while (buf_peek()) {
                if (buf_is_ws() || buf_is_nl()) break;
                current_token.push_back(buf_ch);
                buf_get();
            }
            if (current_token.empty()) throw InvalidToken(L"Empty label", ln, cl, 152u);
            if (!buf_ops) {
                labels[current_token] = tokens.size();
                current_token.clear();
            }
        }
        else if (buf_ch == L'"') { // String text
            buf_get();
            while (buf_get()) {
                if (buf_ch == L'"') break;
                current_token.push_back(buf_ch);
            }
            if (!input) throw InvalidToken(L"EOF encountered when reading string", ln, cl, 153u);
            tokens.push_back(Token(current_token, ln, cl));
            buf_ops++;
            current_token.clear();
        }
        else if (buf_ch == L'\'') { // Char
            buf_get();
            if (!buf_get()) throw InvalidToken(L"EOF encountered when reading char", ln, cl, 154u);
            std::wstring c = std::to_wstring(static_cast<int>(buf_ch));
            if (!buf_get()) throw InvalidToken(L"EOF encountered when reading char", ln, cl, 155u);
            tokens.push_back(Token(c, ln, cl));
            buf_ops++;
        }
        else if (buf_is_ws() || buf_is_nl()) { // Whitespace between
            buf_get();
            do {
                if (buf_is_ws() || buf_is_nl()) break;
            } while (buf_get());
        }
        else { // Anything else
            do {
                if (!buf_is_ws() && !buf_is_nl()) {
                    current_token.push_back(buf_ch);
                    buf_get();
                }
                else {
                    if (!current_token.empty()) {
                        tokens.push_back(Token(current_token, ln, cl));
                        buf_ops++;
                        current_token.clear();
                    }
                    break;
                }
            } while (buf_peek());
        }
    }
    if (!current_token.empty()) {
        tokens.push_back(Token(current_token, ln, cl));
        current_token.clear();
    }
}

#pragma endregion

#pragma region FRAMES
/*
 *  Frame manipulation functions.
 */

 /**
  *  @brief Push frame into frame stack.
  *
  *  @throws FrameStackException E0702 If new frame count exceeds stack frame depth.
  *  @returns Frame from stack.
  */
Frame& BASSInterpreter::push_frame() {
    if (frames.size() + 1 >= opts.depth) throw FrameStackException(L"Depth of frame stack exceeded", 702u);
    Frame x = frames.empty() ? Frame() : Frame(frames.top(), prog);
    frames.push(x);
    return frames.top();
}

/**
 *  @brief Push frame into frame stack with predefined stack (in deque form).
 *
 *  @param dq Deque to form a stack from.
 *  @throws FrameStackException E0703 If new frame count exceeds stack frame depth.
 *  @returns Frame from stack.
 */
Frame& BASSInterpreter::push_frame(const Deqstack& dq) {
    if (frames.size() + 1 >= opts.depth) throw FrameStackException(L"Depth of frame stack exceeded", 703u);
    Frame x = frames.empty() ? Frame() : Frame(frames.top(), prog, dq);
    frames.push(x);
    return frames.top();
}

/**
 *  @brief Pop frame from frame stack.
 *
 *  @throws FrameStackException E0704 If there was a single frame in stack frame.
 *  @returns Frame from stack.
 */
Frame BASSInterpreter::pop_frame() {
    if (frames.size() <= 1) throw FrameStackException(L"Frame stack didn't contain any frames", 704u);
    Frame f = frames.top();
    frames.pop();
    return f;
}

#pragma endregion

#pragma region TOKEN
/*
 *  Token manipulation functions (non-throwing variant).
 *  If token fails to read, null pointer, std::nullopt or default value is returned.
 */

 /**
  *  @brief Get current operation.
  *
  *  @returns Current operation as a token, or Token::nulltk, if there isn't one.
  */
const Token& BASSInterpreter::curr() const {
    if (op == nullptr) return Token::nulltk;
    return *op;
}

/**
 *  @brief Get current token.
 *
 *  @param offs Token offset.
 *  @returns Current token, or Token::nulltk, if there isn't one.
 */
const Token& BASSInterpreter::prev(int offs) const {
    if ((prog + offs) >= tokens.size()) {
        if (tokens.empty()) return Token::nulltk;
        else return tokens.back();
    }
    return tokens.at(prog + offs);
}

/**
 *  @brief Consume next token as a string.
 *
 *  @returns String as a token, or nullptr, if there isn't one.
 */
Token* BASSInterpreter::next() noexcept {
    if (prog >= tokens.size()) return nullptr;
    Token* curr = &tokens.at(prog);
    prog += 1;
    return curr;
}

/**
 *  @brief Consume next token as an operation.
 *
 *  @returns Operation ptr, or nullptr, if there isn't one, or operation was not found.
 */
Operation* BASSInterpreter::next_op() noexcept {
    if (prog >= tokens.size()) return nullptr;
    op = &tokens.at(prog);
    auto r = opset.find(op->str);
    if (r == opset.end()) return nullptr;
    prog += 1;
    return &r->second;
}

/**
 *  @brief Consume next token as a register.
 *
 *  @returns Register ptr, or nullptr, if there isn't one, or register was not found.
 */
Register* BASSInterpreter::next_reg() noexcept {
    if (prog >= tokens.size()) return nullptr;
    Token* l = &tokens.at(prog);
    auto reg = frames.top()[l->str];
    if (!reg) return nullptr;
    prog += 1;
    return reg;
}

/**
 *  @brief Consume next token as a label.
 *
 *  @returns Label's progc, or std::nullopt, if label with that name was not found.
 */
std::optional<size_t> BASSInterpreter::next_label() noexcept {
    if (prog >= tokens.size()) return std::nullopt;
    Token* l = &tokens.at(prog);

    auto r = labels.find(l->str);
    if (r == labels.end()) return std::nullopt;
    prog += 1;
    return r->second;
}

/**
 *  @brief Consume next token as a source value.
 *
 *  @returns Source value in form of a cell_t, or std::nullopt, if token could not be converted to a source.
 */
std::optional<cell_t> BASSInterpreter::next_src() noexcept {
    if (prog >= tokens.size()) return std::nullopt;
    Token* l = &tokens.at(prog);

    bool memref = l->str.rfind(L"$", 0) == 0;
    std::wstring_view opdv(l->str);
    if (memref) opdv = opdv.substr(1);

    auto reg = frames.top()[opdv];
    if (reg) {
        prog += 1;
        return memref ? memory[reg->read()] : reg->read();
    }

    try {
        cell_t val = to_numeric<cell_t>(opdv);
        prog += 1;
        return memref ? memory[val] : val;
    }
    catch (const std::invalid_argument&) {}

    auto d = memory[opdv];
    if (d.has_value()) {
        prog += 1;
        return d.value();
    }

    auto e = expressions.find(opdv);
    if (e != expressions.end()) {
        cell_t val = e->second(this);
        prog += 1;
        return memref ? memory[val] : val;
    }

    return std::nullopt;
}

/**
 *  @brief Consume next token as a destination.
 *
 *  @returns Destination in form of a cell_t ptr, or nullptr, if token could not be converted to a destination.
 */
cell_t* BASSInterpreter::next_dest() noexcept {
    if (prog >= tokens.size()) return nullptr;
    Token* l = &tokens.at(prog);

    bool memref = l->str.rfind(L"$", 0) == 0;
    std::wstring_view opdv(l->str);
    if (memref) opdv = opdv.substr(1);

    auto reg = frames.top()[opdv];
    if (reg) {
        prog += 1;
        return memref ? &memory[reg->read()] : reg->ref();
    }

    try {
        cell_t v = to_numeric<cell_t>(opdv);
        prog += 1;
        return memref ? &memory[v] : nullptr;
    }
    catch (const std::invalid_argument&) {
        return nullptr;
    }
}

/**
 *  @brief Consume next token as an integer.
 *
 *  @returns Integer in form of a cell_t, or std::nullopt, if token could not be converted to a cell_t.
 */
std::optional<cell_t> BASSInterpreter::next_int() noexcept {
    if (prog >= tokens.size()) return std::nullopt;
    Token* l = &tokens.at(prog);
    try {
        cell_t v = to_numeric<cell_t>(l->str);
        prog += 1;
        return v;
    }
    catch (const std::invalid_argument&) {
        return std::nullopt;
    }
}

#pragma endregion

#pragma region TOKEN_T
/*
 *  Token manipulation functions (throwing variant).
 *  If token fails to read, exception is thrown.
 */

 /**
  *  @brief Consume next token as a string.
  *
  *  @throws UnexpectedToken E0102 Failed to convert token to a string.
  *  @returns String as a token, or nullptr, if there isn't one.
  */
Token& BASSInterpreter::next_t() {
    auto v = next();
    if (!v) throw UnexpectedToken(L"Not a STRING", prev(), 102u);
    return *v;
}

/**
 *  @brief Consume next token as an operation.
 *
 *  @throws UnknownOperation E0001 Failed to convert token to operation.
 *  @returns Operation ptr, or nullptr, if there isn't one, or operation was not found.
 */
Operation& BASSInterpreter::next_op_t() {
    auto v = next_op();
    if (!v) throw UnknownOperation(curr().str);
    return *v;
}

/**
 *  @brief Consume next token as a register.
 *
 *  @throws UnexpectedToken E0103 Failed to convert token to a register.
 *  @returns Register ptr, or nullptr, if there isn't one, or register was not found.
 */
Register& BASSInterpreter::next_reg_t() {
    auto v = next_reg();
    if (!v) throw UnexpectedToken(L"Not a REGISTER", prev(), 103u);
    return *v;
}

/**
 *  @brief Consume next token as a label.
 *
 *  @throws UnexpectedToken E0104 Failed to convert token to a label.
 *  @returns Label's progc, or std::nullopt, if label with that name was not found.
 */
size_t BASSInterpreter::next_label_t() {
    auto v = next_label();
    if (!v) throw UnexpectedToken(L"Not a LABEL", prev(), 104u);
    return *v;
}

/**
 *  @brief Consume next token as a source value.
 *
 *  @throws UnexpectedToken E0105 Failed to convert token to a source.
 *  @returns Source value in form of a cell_t, or std::nullopt, if token could not be converted to a source.
 */
cell_t BASSInterpreter::next_src_t() {
    auto v = next_src();
    if (!v) throw UnexpectedToken(L"Not a SOURCE", prev(), 105u);
    return *v;
}

/**
 *  @brief Consume next token as a destination.
 *
 *  @throws UnexpectedToken E0106 Failed to convert token to destination.
 *  @returns Destination in form of a cell_t ptr, or nullptr, if token could not be converted to a destination.
 */
cell_t& BASSInterpreter::next_dest_t() {
    auto v = next_dest();
    if (!v) throw UnexpectedToken(L"Not a DESTINATION", prev(), 106u);
    return *v;
}

/**
 *  @brief Consume next token as an integer.
 *
 *  @throws UnexpectedToken E0107 Failed to convert token to integer.
 *  @returns Integer in form of a cell_t, or std::nullopt, if token could not be converted to a cell_t.
 */
cell_t BASSInterpreter::next_int_t() {
    auto v = next_int();
    if (!v) throw UnexpectedToken(L"Not an INTEGER", prev(), 107u);
    return *v;
}

#pragma endregion

/**
 *  @brief Execute tokenized input.
 *
 *  @returns Program exit code.
 */
int BASSInterpreter::execute() {
    push_frame();
    start = std::chrono::system_clock::now();
    int res = 0;
    while (prog < tokens.size()) {
        auto x = next_op();
        if (sigint_recv) break;
        try {
            if (x == nullptr) throw UnknownOperation(curr().str);
            else {
#ifdef PROFILER
                auto start = std::chrono::system_clock::now();
                auto& tk = curr().str;
#endif
#ifdef DEBUGGER
                if (opts.debugger && BASSDebugger::get().show_operator()) break;
#endif
                res = (*x)(this);
#ifdef PROFILER
                auto end = std::chrono::system_clock::now();
                auto duration_ms = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
                if (x) {
                    prof_time[tk] += duration_ms;
                    prof_calls[tk]++;
                }
#endif
                if (res) break;
            }
        }
        catch (GenericException& e) {
            if (opts.continueOnError) perror(e);
            else return perror(e);
        }
        catch (std::exception& e) {
            return perror(e);
        }
    }
    if (sigint_recv) {
        if (opts.dump) dump(L"Ctrl+C received. Invoking core dump because of -d...");
        else std::wcout << std::endl << "Ctrl+C received, exiting." << std::endl;
    }
    else if (opts.dump) dump(L"Manually invoked core dump.\nYou can disable this behavior by removing -d flag.");
    else if (res == 2) dump(L"Program halt invoked core dump.");
    return res;
}

#pragma region DEBUGGING
/*
 *  Functions that help user debug
 *  problematic sections in code.
 */

 /**
  *  @brief Make internal state dump.
  *
  *  @param detail Dump reason to show to a user.
  */
void BASSInterpreter::dump(const std::wstring detail) const {
    auto dpoint = std::chrono::system_clock::now();
    auto diff = std::chrono::duration_cast<std::chrono::milliseconds>(dpoint - start).count();
    const Regmap& regs = frames.top().reg_view();
    Cellstack stk = frames.top().stk_view();
    std::time_t start_c = std::chrono::system_clock::to_time_t(dpoint);
    std::tm lt_start;
#if _WIN32
    localtime_s(&lt_start, &start_c);
#else
    localtime_r(&start_c, &lt_start);
#endif

    std::wcout << std::endl;
    std::wcout << "-- BASS Core Dump -----------------------------------------------" << std::endl;
    if (!detail.empty()) std::wcout << detail << std::endl;
    std::wcout << " * BASS Interpreter " BUILD_INFO " " << to_wstring(bflags().c_str()) << std::endl;
    std::wcout << " * Program execution took: " << diff << "ms" << std::endl;
    std::wcout << " * Dumped at: " << std::put_time(&lt_start, L"%d-%m-%Y %H:%M:%S") << std::endl;
    std::wcout << " * Program counter: " << prog << "/" << tokens.size() << std::endl;
    std::wcout << " * Program arguments[" << opts.args.size() << "]:";
    for (auto& r : opts.args) std::wcout << " '" << r << "'";
    std::wcout << std::endl;
    std::wcout << " * Last Data: " << memory.ldata() << std::endl;
    std::wcout << " * Option silent: " << (opts.silent ? "yes" : "no") << std::endl;
    std::wcout << " * Option continue on error: " << (opts.continueOnError ? "yes" : "no") << std::endl;
    std::wcout << " * Option manual dump: " << (opts.dump ? "yes" : "no") << std::endl;
    std::wcout << " * Loaded operations[" << opset.size() << "]:";
    for (auto& r : operations) std::wcout << ' ' << r.first;
    std::wcout << std::endl;
    std::wcout << " * Loaded interrupts[" << interrupts.size() << "]:";
    for (auto& r : interrupts) std::wcout << ' ' << r.first;
    std::wcout << std::endl;
    std::wcout << " * Loaded expressions[" << expressions.size() << "]:";
    for (auto& r : expressions) std::wcout << ' ' << r.first;
    std::wcout << std::endl;
    std::wcout << " * Active frames: " << frames.size() << std::endl;
    std::wcout << " * Active registers[" << regs.size() << "]:" << std::endl;
    std::wcout << "Name\tValue\tHex" << std::endl;
    for (auto& r : regs) {
        cell_t v = r.second.read();
        std::wcout << r.first << "\t" << v << "\t" << std::hex << v << std::dec << std::endl;
    }
    std::wcout << " * Active stack[" << stk.size() << "]:";
    while (!stk.empty()) {
        std::wcout << ' ' << stk.top();
        stk.pop();
    }
    std::wcout << std::endl;
#ifdef PROFILER
    std::wcout << " ! Profiler: " << std::endl;
    for (auto& r : prof_time) {
        const std::wstring& op = r.first;
        const size_t& ns = r.second;
        const unsigned long long& calls = prof_calls.at(op);
        const double avg = ns / static_cast<double>(calls);
        std::wcout << r.first << ": " << r.second << "ns, " << calls << "calls (" << avg << "ns avg.)" << std::endl;
    }
#endif
    std::wcout << " * Memory[" << memory.size() << "]:" << std::endl;
    if (opts.compact) std::wcout << " * non-zero cells are not shown" << std::endl;
    std::wcout << "Off\tValue\tHex\tRepr" << std::endl;
    bool skip = false;
    for (size_t i = 0; i < memory.size(); i++) {
        if (sigint_recv) {
            std::wcout << " * " << memory.size() - i << " cells not shown" << std::endl;
            break;
        }
        cell_t s = memory[i];
        wchar_t wc = (wchar_t)s;
        if (opts.compact) {
            if (s) {
                skip = false;
                std::wcout << i << "\t" << s << "\t" << std::hex << s << std::dec << "\t'" << wrepr(wc) << "'" << std::endl;
            }
            else if (!skip) {
                skip = true;
                std::wcout << "..." << std::endl;
            }
        }
        else std::wcout << i << "\t" << s << "\t" << std::hex << s << std::dec << "\t'" << wrepr(wc) << "'" << std::endl;
    }
    auto end = std::chrono::system_clock::now();
    auto duration_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - dpoint).count();
    std::wcout << " * Dump duration: " << duration_ms << "ms" << std::endl;
    std::wcout << "-- BASS Core Dump -----------------------------------------------" << std::endl;
}

/**
 *  @brief Print error description (if GenericException is passed).
 *
 *  @param e Exception to describe.
 */
int BASSInterpreter::perror(GenericException& e) const {
    if (opts.silent) return 3;
    const Token* tk = op;
    std::wstringstream wss;
    if (tk) wss << L"Execution error on '" << op->str << L"' (line " << op->line << L", col " << op->col << L"):" << std::endl;
    else wss << L"Execution error:" << std::endl;
    wss << L"E" << std::setw(4) << std::setfill(L'0') << e.get_code() << L": " << e.wwhat() << std::endl;
    if (opts.dump && !opts.continueOnError) dump(wss.str());
    else std::wcerr << std::endl << wss.str();
    return 3;
}

/**
 *  @brief Print error description. (This function overload is usually unwanted and is considered a bug).
 *
 *  @param e Exception to describe.
 */
int BASSInterpreter::perror(std::exception& e) const {
    dump(L"Encountered fatal uncaught exception\nPlease report this to the developer: " + to_wstring(e.what()));
    return 4;
}

#pragma endregion