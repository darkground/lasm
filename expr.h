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
 * @brief MAJOR expression.
 * @returns Major version of the interpreter.
 */
cell_t expr_majver(LASMInterpreter*) {
	return MAJOR_VERSION;
}

/**
 * @brief MINOR expression.
 * @returns Minor version of the interpreter.
 */
cell_t expr_minver(LASMInterpreter*) {
	return MINOR_VERSION;
}

/**
 * @brief PATCH expression.
 * @returns Patch version of the interpreter.
 */
cell_t expr_patver(LASMInterpreter*) {
	return PATCH_VERSION;
}

/**
 * @brief MEMSZ expression.
 * @returns Memory size.
 */
cell_t expr_memc(LASMInterpreter* i) {
	return static_cast<cell_t>(i->mem().size());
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
 * @brief CELSZ expression.
 * @returns Returns size of build cell type.
 */
cell_t expr_celc(LASMInterpreter* i) {
	return static_cast<cell_t>(sizeof(cell_t));
}

/**
 * @brief PROGC expression.
 * @returns Return current program counter.
 */
cell_t expr_prog(LASMInterpreter* i) {
	return static_cast<cell_t>(i->pc());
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
	{L"MAJOR", expr_majver},
	{L"MINOR", expr_minver},
	{L"PATCH", expr_patver},
	{L"MEMSZ", expr_memc},
	{L"STKSZ", expr_stkc},
	{L"ARGSZ", expr_argc},
	{L"CELSZ", expr_celc},
	{L"PROGC", expr_prog},
	{L"STKTP", expr_stkt}
};

Exprmap LASMInterpreter::expressions = expression_map;