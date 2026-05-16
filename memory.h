#pragma once
#include <map>
#include <optional>
#include <sstream>
#include <string>

#include "except.h"

using Datamap = std::map<std::wstring, size_t, std::less<>>;

/**
 *  @brief Memory class for BASS Interpreter.
 *
 *  A class containing basic utility functions for operating (reading, writing) on
 *  a virtual interpreter memory.
 */
class Memory {
    size_t capacity = 512;
    size_t last_dm = 0;
    cell_t* data;

    Datamap dm;

public:
    Memory(size_t c = 512);
    ~Memory();

    size_t size() const;
    size_t ldata() const;
    size_t ldata(cell_t sz);

    void strwrite(size_t ofs, const std::wstring& v);
    void strwrite(const std::wstring& ofs, const std::wstring& v);
    void strcat(size_t ofs1, size_t ofs2);
    void strcpy(size_t ofs1, size_t ofs2);
    int strcomp(size_t ofs1, size_t ofs2) const;
    size_t strfind(size_t ofs1, size_t ofs2) const;
    void strlower(size_t ofs1);
    void strupper(size_t ofs1);
    size_t strlen(size_t ofs) const;
    std::wstring strread(size_t ofs) const;

    cell_t& operator[](size_t ofs);

    std::optional<cell_t> operator[](const std::wstring_view& ofs) const;
    const cell_t& operator[](size_t ofs) const;
};

/**
 *  @brief Memory access violation.
 *
 *  Detailed exception description:
 *  - E0401: Generic memory access exception.
 *  - E0402: Accessed single byte out of bounds.
 *  - E0403: Accessed string out of bounds.
 *  - E0404: String does not fit in memory.
 */
class MemoryAccessException : public GenericException {
    size_t offs;
    size_t capacity;

public:
    explicit MemoryAccessException(size_t ofs, size_t capacity, unsigned code = 401u) : offs(ofs), capacity(capacity), GenericException(code) {
        std::wstringstream ss;
        ss << "Out of bounds memory access " << offs << " (max accessible is " << (capacity - 1) << ")";
        message = ss.str();
    }
};

/**
 *  @brief Dataword operational exception.
 *
 *  Detailed exception description:
 *  - E0501: Generic dataword exception.
 *  - E0502: Dataword already occupied.
 */
class DatawordException : public GenericException {
    std::wstring dw;

public:
    explicit DatawordException(const std::wstring& dw, unsigned code = 501u) : dw(dw), GenericException(code) {
        std::wstringstream ss;
        ss << "Dataword already occupied: " << dw;
        message = ss.str();
    }
};