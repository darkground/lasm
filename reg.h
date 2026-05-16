#pragma once
#include <string>

#include "build.h"

/**
 *  @brief Register class.
 *
 *  Holds single cell value for intermediate operations.
 */
class Register {
    std::wstring str;
    cell_t value;

public:
    Register(std::wstring ws, cell_t init = 0);
    Register(const Register& other);

    std::wstring name() const;
    cell_t* ref();

    cell_t read() const;
    size_t read_sz() const;
    void write(cell_t v);
};