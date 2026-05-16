#pragma once
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <thread>

#include "engine.h"
#include "except.h"

/**
 *  @brief Interrupt 0: User input (Input)
 *
 *  Inputs:
 *  - AX: Memory offset.
 *  - BX: Input limit.
 *
 *  Outputs:
 *  - Memory write.
 *
 *  Raises:
 *  - OF: Input limit reached.
 *  - OF: Getline failed.
 *
 *  @return Exit code 0.
 */
int int_input(LASMInterpreter* i) {
    Register& offs = i->frame()[L"AX"];
    Register& lim = i->frame()[L"BX"];
    Register& of = i->frame()[L"OF"];
    Register& ce = i->frame()[L"CE"];
    std::wstring input;
    ce.write(std::getline(std::wcin, input) ? 0 : 1);
    size_t l = static_cast<size_t>(lim.read());
    if (l) {
        of.write(input.length() > l);
        input = input.substr(0, l);
    }
    i->mem().strwrite(offs.read_sz(), input);
    return 0;
}

/**
 *  @brief Interrupt 1: Output to console (Output)
 *
 *  Inputs:
 *  - AX: Memory offset.
 *
 *  Outputs:
 *  - Writes to console.
 *
 *  Raises: none
 *
 *  @return Exit code 0.
 */
int int_output(LASMInterpreter* i) {
    Register& offs = i->frame()[L"AX"];
    std::wstring ws = i->mem().strread(offs.read_sz());
    if (!i->options().silent) std::wcout << ws;
    return 0;
}

/**
 *  @brief Interrupt 2: Memory string to register integer (StringToInt)
 *
 *  Inputs:
 *  - AX: Memory offset.
 *
 *  Outputs:
 *  - EX: Resulting integer.
 *
 *  Raises:
 *  - CE: Not an integer.
 *
 *  @return Exit code 0.
 */
int int_sti(LASMInterpreter* i) {
    Register& offs = i->frame()[L"AX"];
    Register& ex = i->frame()[L"EX"];
    Register& ce = i->frame()[L"CE"];
    std::wstring ws = i->mem().strread(offs.read_sz());
    try {
        cell_t val = to_numeric<cell_t>(ws);
        ex.write(val);
        ce.write(0);
    }
    catch (const std::invalid_argument&) {
        ce.write(1);
    }
    return 0;
}

/**
 *  @brief Interrupt 3: Register integer to memory string (IntToString)
 *
 *  Inputs:
 *  - AX: Memory offset.
 *  - BX: Integer value.
 *
 *  Outputs: none
 *
 *  Raises: none
 *
 *  @return Exit code 0.
 */
int int_its(LASMInterpreter* i) {
    Register& offs = i->frame()[L"AX"];
    Register& value = i->frame()[L"BX"];
    std::wstring ws = std::to_wstring(value.read());
    i->mem().strwrite(offs.read_sz(), ws);
    return 0;
}

/**
 *  @brief Interrupt 4: Get string length (StringLength)
 *
 *  Inputs:
 *  - AX: Memory offset.
 *
 *  Outputs:
 *  - EX: String length.
 *
 *  Raises: none
 *
 *  @return Exit code 0.
 */
int int_strlen(LASMInterpreter* i) {
    Register& src = i->frame()[L"AX"];
    Register& dst = i->frame()[L"EX"];
    size_t s = i->mem().strlen(dst.read_sz());
    dst.write(static_cast<cell_t>(s));
    return 0;
}

/**
 *  @brief Interrupt 5: Concatenate two strings (StringConcat)
 *
 *  Inputs:
 *  - AX: Memory offset 1.
 *  - AX: Memory offset 2.
 *
 *  Outputs: none
 *
 *  Raises: none
 *
 *  @return Exit code 0.
 */
int int_strcat(LASMInterpreter* i) {
    Register& src1 = i->frame()[L"AX"];
    Register& src2 = i->frame()[L"BX"];
    i->mem().strcat(src1.read_sz(), src2.read_sz());
    return 0;
}

/**
 *  @brief Interrupt 6: Copy second string into first (StringCopy)
 *
 *  Inputs:
 *  - AX: Memory offset 1.
 *  - AX: Memory offset 2.
 *
 *  Outputs: none
 *
 *  Raises: none
 *
 *  @return Exit code 0.
 */
int int_strcopy(LASMInterpreter* i) {
    Register& src1 = i->frame()[L"AX"];
    Register& src2 = i->frame()[L"BX"];
    i->mem().strcpy(src1.read_sz(), src2.read_sz());
    return 0;
}

/**
 *  @brief Interrupt 7: Compare strings (StringCompare)
 *
 *  Inputs:
 *  - AX: Memory offset 1.
 *  - AX: Memory offset 2.
 *
 *  Outputs:
 *  - EX: Comparison result (strcomp).
 *
 *  Raises: none
 *
 *  @return Exit code 0.
 */
int int_strcomp(LASMInterpreter* i) {
    Register& src1 = i->frame()[L"AX"];
    Register& src2 = i->frame()[L"BX"];
    Register& dst = i->frame()[L"EX"];
    dst.write(i->mem().strcomp(src1.read_sz(), src2.read_sz()));
    return 0;
}

/**
 *  @brief Interrupt 8: Find substring in a string (StringFind)
 *
 *  Inputs:
 *  - AX: Memory string offset.
 *  - AX: Memory substring offset.
 *
 *  Outputs:
 *  - EX: Substring index or -1 if not found.
 *
 *  Raises: none
 *
 *  @return Exit code 0.
 */
int int_strfind(LASMInterpreter* i) {
    Register& src1 = i->frame()[L"AX"];
    Register& src2 = i->frame()[L"BX"];
    Register& dst = i->frame()[L"EX"];
    auto r = i->mem().strfind(src1.read_sz(), src2.read_sz());
    dst.write(r == std::wstring::npos ? -1 : static_cast<cell_t>(r));
    return 0;
}

/**
 *  @brief Interrupt 9: String to lower (StringLower)
 *
 *  Inputs:
 *  - AX: Memory offset.
 *
 *  Outputs:
 *  - Modifies input string.
 *
 *  Raises: none
 *
 *  @return Exit code 0.
 */
int int_strlow(LASMInterpreter* i) {
    Register& src1 = i->frame()[L"AX"];
    i->mem().strlower(src1.read_sz());
    return 0;
}

/**
 *  @brief Interrupt 10: String to upper (StringUpper)
 *
 *  Inputs:
 *  - AX: Memory offset.
 *
 *  Outputs:
 *  - Modifies input string.
 *
 *  Raises: none
 *
 *  @return Exit code 0.
 */
int int_strup(LASMInterpreter* i) {
    Register& src1 = i->frame()[L"AX"];
    i->mem().strupper(src1.read_sz());
    return 0;
}

/**
 *  @brief Interrupt 17: Sleep for defined time (Sleep)
 *
 *  Inputs:
 *  - AX: Milliseconds to sleep.
 *
 *  Outputs: none
 *
 *  Raises: none
 *
 *  @return Exit code 0.
 */
int int_sleep(LASMInterpreter* i) {
    Register& ms = i->frame()[L"AX"];
    std::this_thread::sleep_for(std::chrono::milliseconds(ms.read()));
    return 0;
}


Intmap interrupt_map = {
    {0u, int_input},
    {1u, int_output},
    {2u, int_sti},
    {3u, int_its},
    {4u, int_strlen},
    {5u, int_strcat},
    {6u, int_strcopy},
    {7u, int_strcomp},
    {8u, int_strfind},
    {9u, int_strlow},
    {10u, int_strup},
    {17u, int_sleep}
};

Intmap LASMInterpreter::interrupts = interrupt_map;