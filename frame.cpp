#include "frame.h"

/**
 *  @brief Pop a value from cell stack.
 *
 *	@throws StackException E0602 If stack didn't contain any elements.
 *  @return Cell value.
 */
cell_t Frame::pop() {
	if (stack.empty()) throw StackException(L"Stack didnt contain any elements", 602u);
	cell_t v = stack.top();
	stack.pop();
	return v;
}

/**
 *  @brief Get top a value from cell stack.
 *
 *	@throws StackException E0603 If stack didn't contain any elements.
 *  @return Top cell value.
 */
cell_t Frame::top() {
	if (stack.empty()) throw StackException(L"Stack didnt contain any elements", 603u);
	return stack.top();
}

/**
 *  @brief Get cell stack size.
 *  @return Cell stack size.
 */
size_t Frame::size() {
	return stack.size();
}

/**
 *  @brief Push a value to cell stack.
 *  @param ws Cell value.
 */
void Frame::push(cell_t v) {
	stack.push(v);
}

/**
 *  @brief Get program counter that should be set after this frame pops.
 *  @return Program counter.
 */
size_t& Frame::pc() {
	return prog;
}

/**
 *  @brief Get a view on registry map.
 *  @return Registry map.
 */
const Regmap& Frame::reg_view() const {
	return local;
}

/**
 *  @brief Get a view on cell stack.
 *  @return Cell stack.
 */
const Cellstack& Frame::stk_view() const {
	return stack;
}
/**
 *  @brief Get a pointer to the specified register.
 *
 *  @param ws Register name.
 *  @return A pointer to the register, or nullptr if register was not found.
 */
Register* Frame::operator[](const std::wstring_view& reg) {
	auto r = local.find(reg);
	if (r == local.end()) return nullptr;
	return &r->second;
}

/**
 *  @brief Get the specified register.
 *
 *	@throws std::out_of_range If register with that name didn't exist.
 *  @param ws Register name.
 *  @return A register.
 */
Register& Frame::operator[](const wchar_t* reg) {
	return local.at(std::wstring(reg));
}
