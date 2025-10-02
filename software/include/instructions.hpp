#pragma once

#include "vardef.hpp"

constexpr byte INS_COUNT = 0x10;

INS INS_STO     = 0x0;
INS INS_STC     = 0x1;
INS INS_LD      = 0x2;
INS INS_LDI     = 0x3;
INS INS_ADD     = 0x4;
INS INS_ADDI    = 0x5;
INS INS_SUB     = 0x6;
INS INS_SUBI    = 0x7;
INS INS_AND     = 0x8;
INS INS_OR      = 0x9;
INS INS_XOR     = 0xA;
INS INS_CMP     = 0xB;
INS INS_JZ      = 0xC;
INS INS_JNZ     = 0xD;
INS INS_JMP     = 0xE;
INS INS_LJMP    = 0xF;

INS HINS_STO    = INS_STO  << 4;
INS HINS_STC    = INS_STC  << 4;
INS HINS_LD     = INS_LD   << 4;
INS HINS_LDI    = INS_LDI  << 4;
INS HINS_ADD    = INS_ADD  << 4;
INS HINS_ADDI   = INS_ADDI << 4;
INS HINS_SUB    = INS_SUB  << 4;
INS HINS_SUBI   = INS_SUBI << 4;
INS HINS_AND    = INS_AND  << 4;
INS HINS_OR     = INS_OR   << 4;
INS HINS_XOR    = INS_XOR  << 4;
INS HINS_CMP    = INS_CMP  << 4;
INS HINS_JZ     = INS_JZ   << 4;
INS HINS_JNZ    = INS_JNZ  << 4;
INS HINS_LJMP   = INS_LJMP << 4;