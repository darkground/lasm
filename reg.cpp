#include <string>

#include "build.h"
#include "reg.h"

/**
 * @brief Constructs a new Register object with the given name and initial value.
 *
 * @param ws The name of the register.
 * @param init The initial value of the register.
 */
Register::Register(std::wstring ws, cell_t init) : str(ws), value(init) {}

/**
 * @brief Constructs a deep copy of given Register object.
 *
 * @param other Register to copy.
 */
Register::Register(const Register& other) : str(other.str), value(other.value) {}

/**
 * @brief Returns the name of the register.
 *
 * @return The name of the register as string.
 */
std::wstring Register::name() const {
    return str;
}

/**
 * @brief Returns a reference to the value of the register.
 *
 * @return A pointer to the value of the register.
 */
cell_t* Register::ref() {
    return &value;
}

/**
 * @brief Returns the current value of the register.
 *
 * @return The current value of the register.
 */
cell_t Register::read() const {
    return value;
}

/**
 * @brief Returns the current value of the register as a size_t.
 *
 * @return The current value of the register as size_t.
 */
size_t Register::read_sz() const {
    return static_cast<size_t>(value);
}

/**
 * @brief Sets the value of the register to the given value.
 *
 * @param v The new value for the register.
 */
void Register::write(cell_t v) {
    value = v;
}