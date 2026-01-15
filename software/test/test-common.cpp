#include "translations.hpp"
#include <gtest/gtest.h>

TEST(Common, TranslationArrayCorrect)
{
    EXPECT_EQ(ins_str.at(INS_STO) , "sto" );
    EXPECT_EQ(ins_str.at(INS_STC) , "stc" );
    EXPECT_EQ(ins_str.at(INS_LD)  , "ld"  );
    EXPECT_EQ(ins_str.at(INS_LDI) , "ldi" );
    EXPECT_EQ(ins_str.at(INS_ADD) , "add" );
    EXPECT_EQ(ins_str.at(INS_ADDI), "addi");
    EXPECT_EQ(ins_str.at(INS_SUB) , "sub" );
    EXPECT_EQ(ins_str.at(INS_SUBI), "subi");
    EXPECT_EQ(ins_str.at(INS_AND) , "and" );
    EXPECT_EQ(ins_str.at(INS_OR)  , "or"  );
    EXPECT_EQ(ins_str.at(INS_XOR) , "xor" );
    EXPECT_EQ(ins_str.at(INS_CMP) , "cmp" );
    EXPECT_EQ(ins_str.at(INS_JZ)  , "jz"  );
    EXPECT_EQ(ins_str.at(INS_JNZ) , "jnz" );
    EXPECT_EQ(ins_str.at(INS_JMP) , "jmp" );
    EXPECT_EQ(ins_str.at(INS_LJMP), "ljmp");
}