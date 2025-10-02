#include <cstring>
#include "utils.hpp"

/*
    Valid numbers include:
    Binary Numbers: 0b01010101
    Decimal Numbers: 1234567890 or -123456789
    Hexadecimal Numbers: 0x7F 
*/
Util::IntType Util::isInt(std::string_view token)
{
    bool negative = token.at(0) == '-';

    if(negative) token.remove_prefix(1);

    if(token.find_first_not_of("0123456789") == std::string_view::npos){ return IntType::DEC; }

    if(negative) return IntType::NONE;

    if(token.size() < 3){ return IntType::NONE; }
    if(token.at(0) != '0'){ return IntType::NONE; }
    if(token.at(1) != 'b' && token.at(1) != 'x' && token.at(1) != 'B' && token.at(1) != 'X'){ return IntType::NONE; }

    if(token.at(1) == 'x' || token.at(1) == 'X')
    {
        token.remove_prefix(2);
        if(token.find_first_not_of("0123456789ABCDEFabcdef") != std::string_view::npos){ return IntType::NONE; }
        return IntType::HEX;
    }

    token.remove_prefix(2);
    if(token.find_first_not_of("01") != std::string_view::npos){ return IntType::NONE; }
    return IntType::BIN;
}

void Util::strCopy(char* dest, const char* src)
{
    strcpy(dest, src);
}

void Util::strCopy(char* dest, std::string_view src)
{
    for(size_t i = 0; i < src.size(); i++)
        dest[i] = src.at(i);

    dest[src.size()] = '\0';
}

bool Util::strEq(const char* a, const char* b)
{
    return strcmp(a, b) == 0;
}