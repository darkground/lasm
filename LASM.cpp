#define _SILENCE_CXX17_CODECVT_HEADER_DEPRECATION_WARNING

#include <codecvt>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <locale>

#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

#include "bass.h"

static int usage(std::string usage = "") {
    if (!usage.empty())
        std::cout << "usage: " << usage << std::endl;
    std::cout << "bassi.exe [-csdrb] [--input <filename>] [--memory <size>] [--depth <size>] [--compact] [--help]" << std::endl;
    return 1;
}

static int help() {
    std::cout << "BASS Interpreter " BUILD_INFO " " << bflags() << std::endl;
    std::cout << "A interpreter for Bad Assembly written in C++." << std::endl;
    std::cout << "Courtesy of darkground (c) 2025, an invention born from pure boredom." << std::endl << std::endl;
    usage();
    std::cout << " Flags:" << std::endl;
    std::cout << "  -c\tContinue on error" << std::endl;
    std::cout << "  \tSuppresses internal bass error handling." << std::endl;
    std::cout << "  \tUsage of this is discouraged." << std::endl;
    std::cout << "  -s\tSilent mode" << std::endl;
    std::cout << "  \tDisable STDOUT output." << std::endl;
    std::cout << "  -d\tDump after execution" << std::endl;
    std::cout << "  \tMake core dump to allow for debugging." << std::endl;
    std::cout << "  -r\tRead-only mode" << std::endl;
    std::cout << "  \tAllow just read-only operations and interrupts." << std::endl;
#ifdef DEBUGGER
    std::cout << "  -b\tDebugger" << std::endl;
    std::cout << "  \tEnable debugger." << std::endl;
#endif
    std::cout << " Named inputs:" << std::endl;
    std::cout << "  --input" << std::endl;
    std::cout << "    <filename> string: filename for input" << std::endl;
    std::cout << "  \tFile input." << std::endl;
    std::cout << "  --memory" << std::endl;
    std::cout << "    <size> unsigned integer: memory size, should be higher than zero" << std::endl;
    std::cout << "  \tChange internal memory size of interpreter." << std::endl;
    std::cout << "  --depth" << std::endl;
    std::cout << "    <size> unsigned integer: depth of the stack frame." << std::endl;
    std::cout << "  \tChange internal stack frame size. Higher values allow for deeper" << std::endl;
    std::cout << "  \trecursion, but may slightly increase memory usage." << std::endl;
    std::cout << " Switches:" << std::endl;
    std::cout << "  --compact" << std::endl;
    std::cout << "  \tCurrently disables output of zeros when -d is used." << std::endl;
    std::cout << "  --help" << std::endl;
    std::cout << "  \tShow this." << std::endl;
    std::cout << " Unnamed (positional) inputs will be recognized as an arguments to input program." << std::endl;
    return 1;
}

static int flags(const char line[], ExecutionOptions& opts) {
    for (int i = 1; line[i] != '\0'; i++) {
        switch (line[i]) {
        case 's':
            opts.silent = !opts.silent;
            break;
        case 'c':
            opts.continueOnError = !opts.continueOnError;
            break;
        case 'd':
            opts.dump = !opts.dump;
            break;
        case 'r':
            opts.secure = !opts.secure;
            break;
        case 'b':
#ifdef DEBUGGER
            opts.debugger = !opts.debugger;
            break;
#else
            return usage(std::string("flag -b cannot be used: interpreter compiled with debugger disabled"));
#endif
        default:
            return usage(std::string("unknown flag -") + line[i]);
        }
    }
    return 0;
}

static int named(const char name[], const char value[], ExecutionOptions& opts) {
    std::string sname(name);
    std::string sarg(value);
    if (sname == "--input") {
        opts.inputFile = sarg;
    }
    else if (sname == "--memory") {
        try {
            size_t d = std::stoull(sarg);
            opts.memory = d;
        }
        catch (std::invalid_argument&) {
            return usage("invalid argument for --memory (not a number)");
        }
    }
    else if (sname == "--depth") {
        try {
            size_t d = std::stoull(sarg);
            opts.depth = d;
        }
        catch (std::invalid_argument&) {
            return usage("invalid argument for --memory (not a number)");
        }
    }
    else return -1;
    return 0;
}

static int aswitch(const char name[], ExecutionOptions& opts) {
    std::string sname(name);
    if (sname == "--help") {
        return help();
    }
    else if (sname == "--compact") {
        opts.compact = !opts.compact;
    }
    else if (sname == "--bwaa") {
        std::cout << "Bwaa!" << std::endl;
        return 1;
    }
    else return -1;
    return 0;
}

int main(int argc, char* argv[]) {
    ExecutionOptions opts;
    int i = 1;
    while (i < argc) {
        std::string arg = argv[i];
        if (arg.size() == 1 && arg[0] == '-')
            return usage("no flags provided after a hyphen");
        if (arg[0] == '-' && arg[1] != '-') { // Flag switches
            int rf = flags(argv[i], opts);
            if (rf > 0) return rf;
        }
        else if (arg[0] == '-' && arg[1] == '-') { // Named arguments
            int sr = aswitch(argv[i], opts);
            if (sr > 0) return sr;
            else if (sr == -1) {
                if (i + 1 >= argc)
                    return usage(std::string("provide value for ") + argv[i]);
                int nr = named(argv[i], argv[i + 1], opts);
                if (nr == -1)
                    return usage(std::string("unknown argument ") + argv[i]);
                i++;
            }
        }
        else opts.args.push_back(to_wstring(argv[i])); // Program arguments
        i++;
    }

    if (!opts.inputFile.has_value())
        return usage("no input file provided, did you forget --input?");

    std::wifstream ifs(opts.inputFile.value());
    if (!ifs.is_open())
        return usage("input file not found");

#ifdef _WIN32
    // no support for utf-8? really??
    // http://archives.miloush.net/michkap/archive/2008/03/18/8306597.html
    std::ignore = _setmode(_fileno(stdout), _O_U8TEXT);
    ifs.imbue(std::locale(std::locale(), new std::codecvt_utf8<wchar_t>));
#endif

    BASSInterpreter intr(ifs, opts);
    try {
        intr.tokenize();
        return intr.execute();
    }
    catch (GenericException& e) {
        return intr.perror(e);
    }
    catch (std::exception& e) {
        return intr.perror(e);
    }
}