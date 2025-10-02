#pragma once

#include <array>
#include "instructions.hpp"

inline const std::array<const char*, INS_COUNT> ins_str =
{
    "sto", "stc" , "ld" , "ldi",
    "add", "addi", "sub", "subi",
    "and", "or"  , "xor", "cmp",
    "jz" , "jnz" , "jmp", "ljmp"
};