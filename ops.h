#pragma once
#include <optional>

#include "engine.h"
#include "except.h"

/**
 *  @brief INT operator.
 *
 *  Calls interrupt codes.
 *
 *  Inputs:
 *  - [0] INTEGER Interrupt integer code.
 *
 *  Writes: none
 *
 *  @returns Interrupt exit code.
 */
int op_int(LASMInterpreter* i) {
    cell_t intop = i->next_int_t();
    auto r = LASMInterpreter::interrupts.find(intop);
    if (r == LASMInterpreter::interrupts.end())
        throw UnexpectedToken(L"Not a valid interrupt", i->prev(-1), 108u);
    return (r->second)(i);
}

/**
 *  @brief SET operator.
 *
 *  Moves values and sets registers & memory.
 *
 *  Inputs:
 *  - [0] DESTINATION Interrupt integer code.
 *  - [1] SOURCE Interrupt integer code.
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_set(LASMInterpreter* i) {
    auto& dst = i->next_dest_t();
    cell_t src = i->next_src_t();
    dst = src;
    return 0;
}

/**
 *  @brief JMT operator.
 *
 *  Jump to specified code point.
 *
 *  Inputs:
 *  - [0] LABEL Label to jump to.
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_jmt(LASMInterpreter* i) {
    size_t npc = i->next_label_t();
    i->pc() = npc;
    return 0;
}

/**
 *  @brief JEZ operator.
 *
 *  Jump to specified code point if CR is zero.
 *
 *  Inputs:
 *  - [0] LABEL Label to jump to.
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_jez(LASMInterpreter* i) {
    size_t npc = i->next_label_t();
    Register& ce = i->frame()[L"CR"];
    if (!ce.read()) i->pc() = npc;
    return 0;
}

/**
 *  @brief JNZ operator.
 *
 *  Jump to specified code point if CR is not zero.
 *
 *  Inputs:
 *  - [0] LABEL Label to jump to.
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_jnz(LASMInterpreter* i) {
    size_t npc = i->next_label_t();
    Register& ce = i->frame()[L"CR"];
    if (ce.read()) i->pc() = npc;
    return 0;
}

/**
 *  @brief ADD operator.
 *
 *  Add source to destination.
 *
 *  Inputs:
 *  - [0] DESTINATION Value 1.
 *  - [1] SOURCE Value 2.
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_add(LASMInterpreter* i) {
    auto& dst = i->next_dest_t();
    cell_t src = i->next_src_t();
    dst += src;
    return 0;
}

/**
 *  @brief SUB operator.
 *
 *  Subtract source from destination.
 *
 *  Inputs:
 *  - [0] DESTINATION Value 1.
 *  - [1] SOURCE Value 2.
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_sub(LASMInterpreter* i) {
    auto& dst = i->next_dest_t();
    cell_t src = i->next_src_t();
    dst -= src;
    return 0;
}

/**
 *  @brief MUL operator.
 *
 *  Multiply source with destination.
 *
 *  Inputs:
 *  - [0] DESTINATION Value 1.
 *  - [1] SOURCE Value 2.
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_mul(LASMInterpreter* i) {
    auto& dst = i->next_dest_t();
    cell_t src = i->next_src_t();
    dst *= src;
    return 0;
}

/**
 *  @brief DIV operator.
 *
 *  Divide destination by source.
 *
 *  Inputs:
 *  - [0] DESTINATION Value 1.
 *  - [1] SOURCE Value 2.
 *
 *  Writes: none
 *
 *  @throws InvalidArgument Zero division error.
 *  @returns Exit code 0.
 */
int op_div(LASMInterpreter* i) {
    auto& dst = i->next_dest_t();
    cell_t src = i->next_src_t();
    if (src == 0) throw InvalidArgument(L"Zero division", i->prev(-1).str, 203u);
    dst /= src;
    return 0;
}

/**
 *  @brief MOD operator.
 *
 *  Get remainder of division of destination by source.
 *
 *  Inputs:
 *  - [0] DESTINATION Value 1.
 *  - [1] SOURCE Value 2.
 *
 *  Writes: none
 *
 *  @throws InvalidArgument Zero division error.
 *  @returns Exit code 0.
 */
int op_mod(LASMInterpreter* i) {
    auto& dst = i->next_dest_t();
    cell_t src = i->next_src_t();
    if (src == 0) throw InvalidArgument(L"Zero division", i->prev(-1).str, 203u);
    dst %= src;
    return 0;
}

/**
 *  @brief CEQ operator.
 *
 *  Compare equality of two values: v1 == v2.
 *
 *  Inputs:
 *  - [0] SOURCE Value 1.
 *  - [1] SOURCE Value 2.
 *
 *  Writes:
 *  - CR: Comparison result.
 *
 *  @returns Exit code 0.
 */
int op_ceq(LASMInterpreter* i) {
    cell_t src1 = i->next_src_t();
    cell_t src2 = i->next_src_t();
    Register& ce = i->frame()[L"CR"];
    ce.write(src1 == src2);
    return 0;
}

/**
 *  @brief CNE operator.
 *
 *  Compare equality of two values: v1 != v2.
 *
 *  Inputs:
 *  - [0] SOURCE Value 1.
 *  - [1] SOURCE Value 2.
 *
 *  Writes:
 *  - CR: Comparison result.
 *
 *  @returns Exit code 0.
 */
int op_cne(LASMInterpreter* i) {
    cell_t src1 = i->next_src_t();
    cell_t src2 = i->next_src_t();
    Register& ce = i->frame()[L"CR"];
    ce.write(src1 != src2);
    return 0;
}

/**
 *  @brief CLT operator.
 *
 *  Compare equality of two values: v1 < v2.
 *
 *  Inputs:
 *  - [0] SOURCE Value 1.
 *  - [1] SOURCE Value 2.
 *
 *  Writes:
 *  - CR: Comparison result.
 *
 *  @returns Exit code 0.
 */
int op_clt(LASMInterpreter* i) {
    cell_t src1 = i->next_src_t();
    cell_t src2 = i->next_src_t();
    Register& ce = i->frame()[L"CR"];
    ce.write(src1 < src2);
    return 0;
}

/**
 *  @brief CMT operator.
 *
 *  Compare equality of two values: v1 > v2.
 *
 *  Inputs:
 *  - [0] SOURCE Value 1.
 *  - [1] SOURCE Value 2.
 *
 *  Writes:
 *  - CR: Comparison result.
 *
 *  @returns Exit code 0.
 */
int op_cmt(LASMInterpreter* i) {
    cell_t src1 = i->next_src_t();
    cell_t src2 = i->next_src_t();
    Register& ce = i->frame()[L"CR"];
    ce.write(src1 > src2);
    return 0;
}

/**
 *  @brief CLE operator.
 *
 *  Compare equality of two values: v1 <= v2.
 *
 *  Inputs:
 *  - [0] SOURCE Value 1.
 *  - [1] SOURCE Value 2.
 *
 *  Writes:
 *  - CR: Comparison result.
 *
 *  @returns Exit code 0.
 */
int op_cle(LASMInterpreter* i) {
    cell_t src1 = i->next_src_t();
    cell_t src2 = i->next_src_t();
    Register& ce = i->frame()[L"CR"];
    ce.write(src1 <= src2);
    return 0;
}

/**
 *  @brief CME operator.
 *
 *  Compare equality of two values: v1 >= v2.
 *
 *  Inputs:
 *  - [0] SOURCE Value 1.
 *  - [1] SOURCE Value 2.
 *
 *  Writes:
 *  - CR: Comparison result.
 *
 *  @returns Exit code 0.
 */
int op_cme(LASMInterpreter* i) {
    cell_t src1 = i->next_src_t();
    cell_t src2 = i->next_src_t();
    Register& ce = i->frame()[L"CR"];
    ce.write(src1 >= src2);
    return 0;
}

/**
 *  @brief CEQ operator.
 *
 *  Immediately halt execution.
 *
 *  Inputs: none
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_hlt(LASMInterpreter* i) {
    return static_cast<int>(i->next_src().value_or(1));
}

/**
 *  @brief DDT operator.
 *
 *  Define data in memory.
 *
 *  Inputs:
 *  - [0]:
 *      SOURCE Memory offset.
 *      DATAWORD Dataword offset.
 *  - [1] STRING Text string.
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_ddt(LASMInterpreter* i) {
    auto src = i->next_src();
    if (src) {
        auto& str = i->next_t();
        i->mem().strwrite(*src, str.str);
        return 0;
    }
    else {
        auto& dw = i->next_t();
        auto& str = i->next_t();
        i->mem().strwrite(dw.str, str.str);
        return 0;
    }
}

/**
 *  @brief PSH operator.
 *
 *  Push values to stack.
 *
 *  Inputs:
 *  - [0] SOURCE Value to push.
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_psh(LASMInterpreter* i) {
    cell_t src = i->next_src_t();
    i->frame().push(src);
    return 0;
}

/**
 *  @brief POP operator.
 *
 *  Pop values from stack.
 *
 *  Inputs:
 *  - [0] DESTINATION Destination to set to popped value.
 *
 *  Writes:
 *  - CE: Success boolean indicator.
 *
 *  @returns Exit code 0.
 */
int op_pop(LASMInterpreter* i) {
    Register& ce = i->frame()[L"CE"];
    auto& dst = i->next_dest_t();
    try {
        dst = i->frame().pop();
        ce.write(0);
    }
    catch (const StackException&) {
        ce.write(1);
    }
    return 0;
}

/**
 *  @brief ARG operator.
 *
 *  Write console argument to memory.
 *
 *  Inputs:
 *  - [0] SOURCE Memory offset.
 *  - [1] INTEGER Argument index.
 *
 *  @throws InvalidArgument Argument index is out of bounds.
 *  @returns Exit code 0.
 */
int op_arg(LASMInterpreter* i) {
    auto& args = i->options().args;
    cell_t src = i->next_src_t();
    auto idx = static_cast<size_t>(i->next_int_t());
    if (idx >= args.size())
        throw InvalidArgument(L"Argument index out of bounds, vector size is " + std::to_wstring(args.size()), i->prev(-1).str);
    i->mem().strwrite(static_cast<size_t>(src), args[idx]);
    return 0;
}

/**
 *  @brief BOR operator.
 *
 *  Bitwise or operation: v1 | v2.
 *
 *  Inputs:
 *  - [0] SOURCE Value 1.
 *  - [1] SOURCE Value 2.
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_bor(LASMInterpreter* i) {
    auto& dst = i->next_dest_t();
    cell_t src = i->next_src_t();
    dst |= src;
    return 0;
}

/**
 *  @brief BND operator.
 *
 *  Bitwise and operation: v1 & v2.
 *
 *  Inputs:
 *  - [0] SOURCE Value 1.
 *  - [1] SOURCE Value 2.
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_bnd(LASMInterpreter* i) {
    auto& dst = i->next_dest_t();
    cell_t src = i->next_src_t();
    dst &= src;
    return 0;
}

/**
 *  @brief BXR operator.
 *
 *  Bitwise xor operation: v1 ^ v2.
 *
 *  Inputs:
 *  - [0] SOURCE Value 1.
 *  - [1] SOURCE Value 2.
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_bxr(LASMInterpreter* i) {
    auto& dst = i->next_dest_t();
    cell_t src = i->next_src_t();
    dst ^= src;
    return 0;
}

/**
 *  @brief BNT operator.
 *
 *  Bitwise not operation: ~v1.
 *
 *  Inputs:
 *  - [0] SOURCE Value 1.
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_bnt(LASMInterpreter* i) {
    auto& dst = i->next_dest_t();
    dst = ~dst;
    return 0;
}

/**
 *  @brief BLS operator.
 *
 *  Bitwise left shift operation: v1 << v2.
 *
 *  Inputs:
 *  - [0] SOURCE Value 1.
 *  - [1] SOURCE Value 2.
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_bls(LASMInterpreter* i) {
    auto& dst = i->next_dest_t();
    cell_t src = i->next_src_t();
    dst <<= src;
    return 0;
}

/**
 *  @brief BRS operator.
 *
 *  Bitwise right shift operation: v1 >> v2.
 *
 *  Inputs:
 *  - [0] SOURCE Value 1.
 *  - [1] SOURCE Value 2.
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_brs(LASMInterpreter* i) {
    auto& dst = i->next_dest_t();
    cell_t src = i->next_src_t();
    dst >>= src;
    return 0;
}

/**
 *  @brief CAL operator.
 *
 *  Call label as a function.
 *
 *  Inputs:
 *  - [0] LABEL Label/Function name.
 *  - [1+] SOURCE Function arguments to push to stack.
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_cal(LASMInterpreter* i) {
    size_t npc = i->next_label_t();
    size_t back = i->pc();
    Deqstack stk;
    std::optional<cell_t> x;
    while (x = i->next_src()) stk.push_front(x.value());
    i->push_frame(stk);
    i->pc() = npc;
    return 0;
}

/**
 *  @brief RET operator.
 *
 *  Return from a function.
 *
 *  Inputs:
 *  - [0] SOURCE Function return value.
 *
 *  Writes:
 *  - FR: Function return value.
 *
 *  @returns Exit code 0.
 */
int op_ret(LASMInterpreter* i) {
    cell_t retv = i->next_src_t();
    Frame f = i->pop_frame();
    Register& fr = i->frame()[L"FR"];
    fr.write(retv);
    i->pc() = f.pc();
    return 0;
}

/**
 *  @brief RNS operator.
 *
 *  Set random seed.
 *
 *  Inputs:
 *  - [0] SOURCE Integer seed.
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_rns(LASMInterpreter* i) {
    cell_t src1 = i->next_src_t();
    i->set_seed(src1);
    return 0;
}

/**
 *  @brief RNG operator.
 *
 *  Generate number using random seed.
 *
 *  Inputs:
 *  - [0] DESTINATION Destination to write random number to.
 *  - [1] SOURCE Min value.
 *  - [2] SOURCE Max value.
 *
 *  Writes: none
 *
 *  @returns Exit code 0.
 */
int op_rng(LASMInterpreter* i) {
    auto& dst = i->next_dest_t();
    cell_t src1 = i->next_src_t();
    cell_t src2 = i->next_src_t();
    if (src1 > src2)
        throw InvalidArgument(L"Max range should be lower or equal to min range", std::to_wstring(src2), 202u);

    std::uniform_int_distribution<cell_t> dist(src1, src2);
    dst = dist(i->get_rng());
    return 0;
}

/**
 *  @brief ALL operator.
 *
 *  Allocate memory data.
 *
 *  Inputs:
 *  - [0] SOURCE Memory to allocate.
 *
 *  Writes: none
 *
 *  @throws InvalidArgument If memory allocate is below or equals to zero.
 *  @returns Exit code 0.
 */
int op_all(LASMInterpreter* i) {
    cell_t src1 = i->next_src_t();
    if (src1 <= 0)
        throw InvalidArgument(L"Expected value above zero", std::to_wstring(src1), 204u);
    i->mem().ldata(src1);
    return 0;
}


Opmap operation_map = {
    {L"INT", op_int},
    {L"SET", op_set},
    {L"HLT", op_hlt},
    {L"JMT", op_jmt},
    {L"JEZ", op_jez},
    {L"JNZ", op_jnz},
    {L"ADD", op_add},
    {L"SUB", op_sub},
    {L"MUL", op_mul},
    {L"DIV", op_div},
    {L"MOD", op_mod},
    {L"CEQ", op_ceq},
    {L"CNE", op_cne},
    {L"CLT", op_clt},
    {L"CMT", op_cmt},
    {L"CLE", op_cle},
    {L"CME", op_cme},
    {L"PSH", op_psh},
    {L"POP", op_pop},
    {L"DDT", op_ddt},
    {L"ARG", op_arg},
    {L"BOR", op_bor},
    {L"BND", op_bnd},
    {L"BXR", op_bxr},
    {L"BNT", op_bnt},
    {L"BLS", op_bls},
    {L"BRS", op_brs},
    {L"CAL", op_cal},
    {L"RET", op_ret},
    {L"RNS", op_rns},
    {L"RNG", op_rng},
    {L"ALL", op_all}
};

Opmap LASMInterpreter::operations = operation_map;