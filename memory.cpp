#include "build.h"
#include "memory.h"
#include "util.h"

/**
 *  @brief Construct new Memory with the given capacity.
 *
 *  @param c The capacity of the memory object in cells.
 */
Memory::Memory(size_t c) : capacity(c) {
    data = new cell_t[capacity];
    std::fill_n(data, capacity, cell_t());
}

/**
 *  @brief Memory object deconstructor.
 */
Memory::~Memory() {
    delete[] data;
}

/**
 *  @brief Get the size of the memory object in cells.
 *
 *  @return The size of the memory object in cells.
 */
size_t Memory::size() const {
    return capacity;
}

/**
 *  @brief Get the last dataword index used by the memory object.
 *
 *  @return The last dataword index used by the memory object.
 */
size_t Memory::ldata() const {
    return last_dm;
}

/**
 *  @brief Advance last dataword index by specified amount.
 */
size_t Memory::ldata(cell_t sz) {
    return (last_dm += static_cast<size_t>(sz));
}

/**
 *  @brief Write a string to the memory object at the given offset from the beginning.
 *
 *  @throws MemoryAccessException E0403 If string does not fit in memory.
 *  @param ofs The offset from the beginning of the memory object in cells.
 *  @param v The string to write to the memory object.
 */
void Memory::strwrite(size_t ofs, const std::wstring& v) {
    size_t sz = v.size();
    if (ofs + sz >= capacity) throw MemoryAccessException(ofs + sz, capacity, 403u);
    for (size_t i = 0; i < sz; i++)
        data[ofs + i] = static_cast<cell_t>(v[i]);
    data[ofs + sz] = 0;
}

/**
 *  @brief Write a string to the memory object at the given offset from the beginning, with the string's length prepended.
 *
 *  @throws DatawordException E0502 If dataword is already taken.
 *  @param ofs The offset from the beginning of the memory object in cells.
 *  @param v The string to write to the memory object.
 */
void Memory::strwrite(const std::wstring& ofs, const std::wstring& v) {
    if (dm.find(ofs) != dm.end()) throw DatawordException(ofs, 502u);
    size_t len = v.size() + 1;
    dm[ofs] = last_dm;
    strwrite(last_dm, v);
    last_dm += len;
}

/**
 *  @brief Concatenate two strings in the memory object at the given offsets.
 *
 *  @throws MemoryAccessException E0404 If concatenated string does not fit in memory.
 *  @param ofs1 The first string's offset from the beginning of the memory object in cells.
 *  @param ofs2 The second string's offset from the beginning of the memory object in cells.
 */
void Memory::strcat(size_t ofs1, size_t ofs2) {
    size_t x1 = strlen(ofs1);
    size_t x2 = strlen(ofs2);
    size_t p = 0;
    if (ofs1 + x1 + x2 >= capacity) throw MemoryAccessException(ofs1 + x1 + x2, capacity, 404u);
    wchar_t ch = static_cast<wchar_t>(data[ofs2]);
    while (ch != '\0') {
        data[ofs1 + x1 + (p++)] = ch;
        ch = static_cast<wchar_t>(data[ofs2 + p]);
    }
    data[ofs1 + x1 + x2] = 0;
}

/**
 *  @brief Copy one string in the memory object to another.
 *
 *  @throws MemoryAccessException E0404 If copied string at the place of first does not fit in memory.
 *  @param ofs1 The first string's offset from the beginning of the memory object in cells.
 *  @param ofs2 The second string's offset from the beginning of the memory object in cells.
 */
void Memory::strcpy(size_t ofs1, size_t ofs2) {
    size_t x2 = strlen(ofs2);
    size_t p = 0;
    if (ofs1 + x2 >= capacity) throw MemoryAccessException(ofs1 + x2, capacity, 404u);
    wchar_t ch = static_cast<wchar_t>(data[ofs2]);
    while (ch != '\0') {
        data[ofs1 + (p++)] = ch;
        ch = static_cast<wchar_t>(data[ofs2 + p]);
    }
    data[ofs1 + x2] = 0;
}

/**
 *  @brief Compare two strings in the memory object.
 *
 *  @param ofs1 The first string's offset from the beginning of the memory object in cells.
 *  @param ofs2 The second string's offset from the beginning of the memory object in cells.
 *  @return 0 if the two strings are equal, a negative number if the first string is less than the second string, or a positive number if the first string is greater than the second string.
 */
int Memory::strcomp(size_t ofs1, size_t ofs2) const {
    std::wstring ws1 = strread(ofs1);
    std::wstring ws2 = strread(ofs2);
    return ws1.compare(ws2);
}

/**
 *  @brief Find the first occurrence of a string in the memory object.
 *
 *  @param ofs1 The string's offset from the beginning of the memory object in cells.
 *  @param ofs2 The substring's offset from the beginning of the memory object in cells.
 *  @return The index of the first occurrence of the second string in the first string, or std::wstring::npos if no such occurence exists.
 */
size_t Memory::strfind(size_t ofs1, size_t ofs2) const {
    std::wstring ws1 = strread(ofs1);
    std::wstring ws2 = strread(ofs2);
    return ws1.find(ws2);
}

/**
 *  @brief Convert a string to lowercase.
 *
 *  @param ofs The offset from the beginning of the memory object in cells to convert.
 */
void Memory::strlower(size_t ofs1) {
    std::wstring ws1 = strread(ofs1);
    std::wstring lower = to_lower(ws1);
    strwrite(ofs1, lower);
}

/**
 *  @brief Convert a string to uppercase.
 *
 *  @param ofs The offset from the beginning of the memory object in cells to convert.
 */
void Memory::strupper(size_t ofs1) {
    std::wstring ws1 = strread(ofs1);
    std::wstring upper = to_upper(ws1);
    strwrite(ofs1, upper);
}

/**
 *  @brief Get the length of a string in the memory object.
 *
 *  @throws MemoryAccessException E0403 If string is not null-terminated and reading it results in exceeding memory size
 *  @param ofs The offset from the beginning of the memory object in cells to measure.
 *  @return The length of the string at the given offset.
 */
size_t Memory::strlen(size_t ofs) const {
    if (ofs >= capacity) throw MemoryAccessException(ofs, capacity, 403u);
    size_t i = ofs;
    wchar_t ch = static_cast<wchar_t>((*this)[ofs]);
    while (ch != '\0') {
        i++;
        ch = static_cast<wchar_t>((*this)[i]);
    }
    return i - ofs;
}

/**
 *  @brief Read a string from the memory object at the given offset.
 *
 *  @throws MemoryAccessException E0403 If string is not null-terminated and reading it results in exceeding memory size
 *  @param ofs The offset from the beginning of the memory object in cells to read from.
 *  @return A string containing the string stored at the given offset.
 */
std::wstring Memory::strread(size_t ofs) const {
    if (ofs >= capacity) throw MemoryAccessException(ofs, capacity, 403u);
    size_t i = ofs;
    wchar_t ch = static_cast<wchar_t>((*this)[ofs]);
    std::wstring ws;
    while (ch != '\0') {
        ws.push_back(ch);
        i++;
        ch = static_cast<wchar_t>((*this)[i]);
    }
    return ws;
}

/**
 *  @brief Get cell at the given offset from the beginning of the memory object.
 *
 *  @param ofs The offset from the beginning of the memory object in cells.
 *  @return Cell at the given offset.
 */
cell_t& Memory::operator[](size_t ofs) {
    if (ofs >= capacity) throw MemoryAccessException(ofs, capacity, 402u);
    return data[ofs];
}

/**
 *  @brief Get const cell at the given offset from the beginning of the memory object.
 *
 *  @param ofs The offset from the beginning of the memory object in cells.
 *  @return Const cell at the given offset.
 */
const cell_t& Memory::operator[](size_t ofs) const {
    if (ofs >= capacity) throw MemoryAccessException(ofs, capacity, 402u);
    return data[ofs];
}

/**
 *  @brief Get the dataword index of a dataword in the memory object.
 *
 *  @param ofs The offset from the beginning of the memory object in cells to search for.
 *  @return An optional containing the dataword index of the given offset if it exists, or std::nullopt otherwise.
 */
std::optional<cell_t> Memory::operator[](const std::wstring_view& ofs) const {
    auto m = dm.find(ofs);
    if (m == dm.end()) return std::nullopt;
    return static_cast<cell_t>(m->second);
}