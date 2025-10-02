#pragma once

#include <cstdint>
#include <cstddef>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef bool bit;
typedef u8 nibble;
typedef u8 word;        // 4-bits wide
typedef i8 sword;
typedef u8 byte;
typedef i8 sbyte;
typedef u16 dbyte;
typedef u32 qbyte;

#define INS constexpr byte