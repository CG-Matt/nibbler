#pragma once

#include <string_view>

namespace Util
{
    enum class IntType
    {
        NONE = 0,
        BIN = 2,
        DEC = 10,
        HEX = 16
    };
    
    IntType isInt(std::string_view token);

    void strCopy(char* dest, const char* src);

    void strCopy(char* dest, std::string_view src);

    bool strEq(const char* a, const char* b);
};