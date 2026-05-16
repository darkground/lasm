#pragma once
#include "engine.h"

/**
 * @brief LDATA expression.
 * @returns Last available memory data cell.
 */
cell_t expr_ldata(LASMInterpreter* i) {
	return static_cast<cell_t>(i->mem().ldata());
}

/**
 * @brief STKSZ expression.
 * @returns Stack item count.
 */
cell_t expr_stkc(LASMInterpreter* i) {
	return static_cast<cell_t>(i->frame().size());
}

/**
 * @brief ARGSZ expression.
 * @returns Console argument vector size.
 */
cell_t expr_argc(LASMInterpreter* i) {
	return static_cast<cell_t>(i->options().args.size());
}

/**
 * @brief STKTP expression.
 * @throws StackException E0603 If stack is empty.
 * @returns Stack top.
 */
cell_t expr_stkt(LASMInterpreter* i) {
	auto& s = i->frame().stk_view();
	return s.top();
}


Exprmap expression_map = {
	{L"LDATA", expr_ldata},
	{L"STKSZ", expr_stkc},
	{L"ARGSZ", expr_argc},
	{L"STKTP", expr_stkt}
};

Exprmap LASMInterpreter::expressions = expression_map;