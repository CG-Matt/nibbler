#include "cpu.hpp"
#include "memman.hpp"
#include "instructions.hpp"
#include <gtest/gtest.h>

static CPU CPUInit(word* memory, std::size_t memory_size, byte* program)
{
    CPU processor;

    // Initialised the memory handler
    MemoryHandler::init(memory, memory_size);

    processor.attach_program_memory(program);
    processor.attachDataReadHandle(MemoryHandler::readData);
    processor.attachDataWriteHandle(MemoryHandler::writeData);
    processor.reset();

    return processor;
}

TEST(CPUTest, InstructionSTO)
{
    // Set up memory for the CPU
    word memory = 0;
    byte program[] =
    {
        HINS_LDI  | 0b0111,             // Load 7 into A register
        HINS_STO  | 0b0000,             // Store it at memory location 0
    };
    
    // Set up the CPU itself
    CPU cpu = CPUInit(&memory, 1, program);

    ASSERT_NE(cpu.step(), 0);           // Run the load immediate instruction
    word old_status = cpu.C;            // Store the state of the control register
    ASSERT_NE(cpu.step(), 0);           // Run the store instruction
    word new_status = cpu.C;            // Store the state of the control register after execution

    // Check that the expected values was stored into memory
    EXPECT_EQ(memory, 0b0111);          // Value in ram should be set
    EXPECT_EQ(old_status, new_status);  // The state of the control register should not be affected
}

TEST(CPUTest, InstructionSTC)
{
    // Set up memory for the CPU
    word old_status, new_status, memory = 0;
    word cz_set = 0b0001;
    word cn_set = 0b1000;
    byte program[] =
    {
        HINS_LDI  | 0b0000,             // Load 0 into A register
        HINS_STC  | 0b0000,             // Store control register at memory location 0
        HINS_LDI  | 0b1000,             // Load -8 into A register
        HINS_STC  | 0b0000,             // Store control register at memory location 0
    };
    
    // Set up the CPU itself
    CPU cpu = CPUInit(&memory, 1, program);

    ASSERT_NE(cpu.step(), 0);           // Run the load immediate instruction
    old_status = cpu.C;                 // Store the state of the control register
    ASSERT_NE(cpu.step(), 0);           // Run the store control instruction
    new_status = cpu.C;                 // Store the state of the control register after execution

    // Check that the expected values was stored into memory
    EXPECT_EQ(memory, cz_set);          // Value in ram should be set
    EXPECT_EQ(old_status, new_status);  // The state of the control register should not be affected

    ASSERT_NE(cpu.step(), 0);           // Run the load immediate instruction
    old_status = cpu.C;                 // Store the state of the control register
    ASSERT_NE(cpu.step(), 0);           // Run the store control instruction
    new_status = cpu.C;                 // Store the state of the control register after execution

    // Check that the expected values was stored into memory
    EXPECT_EQ(memory, cn_set);          // Value in ram should be set
    EXPECT_EQ(old_status, new_status);  // The state of the control register should not be affected
}

TEST(CPUTest, InstructionLD)
{
    // Set up memory for the CPU
    word memory = 0b0100, cz_set = 0b0001, cn_set = 0b1000;
    byte program[] =
    {
        HINS_LDI  | 0b0000,             // Load 0 into A register
        HINS_LD   | 0b0000,             // Load data at address 0 into A register
        HINS_LD   | 0b0000,             // Load data at address 0 into A register
        HINS_LD   | 0b0000              // Load data at address 0 into A register
    };
    
    // Set up the CPU itself
    CPU cpu = CPUInit(&memory, 1, program);

    ASSERT_NE(cpu.step(), 0);           // Run the load immediate instruction
    ASSERT_NE(cpu.step(), 0);           // Run the load from address instruction

    // Check that the expected values was read from memory
    EXPECT_EQ(cpu.A, memory);           // Value in the accumulator should be copied
    EXPECT_EQ(cpu.C, 0b0000);           // Control register should be clear

    memory = 0b0000;                    // Change the value stored in memory
    ASSERT_NE(cpu.step(), 0);           // Run the load from address instruction

    // Check that the expected values was read from memory
    EXPECT_EQ(cpu.A, memory);           // Value in the accumulator should be copied
    EXPECT_EQ(cpu.C, cz_set);           // Control register should have zero flag set

    memory = 0b1000;                    // Change the value stored in memory
    ASSERT_NE(cpu.step(), 0);           // Run the load from address instruction

    // Check that the expected values was read from memory
    EXPECT_EQ(cpu.A, memory);           // Value in the accumulator should be copied
    EXPECT_EQ(cpu.C, cn_set);           // Control register should have negative flag set
}

TEST(CPUTest, InstructionLDI)
{
    // Set up memory for the CPU
    word memory, cz_set = 0b0001, cn_set = 0b1000;
    byte program[] =
    {
        HINS_LDI  | 0b0100,             // Load 4 into A register
        HINS_LDI  | 0b0000,             // Load 0 into A register
        HINS_LDI  | 0b1000              // Load -8 into A register
    };
    
    // Set up the CPU itself
    CPU cpu = CPUInit(&memory, 1, program);

    ASSERT_NE(cpu.step(), 0);           // Run the load immediate instruction

    // Check that the expected values was loaded into the A register
    EXPECT_EQ(cpu.A, 0b0100);           // Value in the accumulator should be copied
    EXPECT_EQ(cpu.C, 0b0000);           // Control register should be clear
    
    ASSERT_NE(cpu.step(), 0);           // Run the load immediate instruction

    // Check that the expected values was loaded into the A register
    EXPECT_EQ(cpu.A, 0b0000);           // Value in the accumulator should be copied
    EXPECT_EQ(cpu.C, cz_set);           // Control register should have zero flag set

    ASSERT_NE(cpu.step(), 0);           // Run the load immediate instruction

    // Check that the expected values was loaded into the A register
    EXPECT_EQ(cpu.A, 0b1000);           // Value in the accumulator should be copied
    EXPECT_EQ(cpu.C, cn_set);           // Control register should have negative flag set
}

TEST(CPUTest, InstructionADD)
{
    
}

TEST(CPUTest, InstructionADDI)
{

}

TEST(CPUTest, InstructionSUB)
{

}

TEST(CPUTest, InstructionSUBI)
{

}

TEST(CPUTest, InstructionAND)
{

}

TEST(CPUTest, InstructionOR)
{

}

TEST(CPUTest, InstructionXOR)
{

}

TEST(CPUTest, InstructionCMP)
{

}

TEST(CPUTest, InstructionJZ)
{
    
}


TEST(CPUTest, InstructionJNZ)
{

}

TEST(CPUTest, InstructionJMP)
{

}

TEST(CPUTest, InstructionLJMP)
{

}