#pragma once

#include "vardef.hpp"

/**
 * Control register structure:
 * bit 0 -> Zero flag
 * bit 1 -> Carry flag
 * bit 2 -> Overflow flag
 * bit 3 -> Negative flag
**/

class CPU
{
    public:

        // Registers
        byte PC;                            // Program Counter

        word A;                             // Accumulator
        word C;                             // Control Register
        word IR;                            // Instruction register

        word data_latch;                    // Data input / output latch for the CPU
        // byte address_latch;                 // Address input/output latch

    private:

        // Allocation Pointers
        byte* instruction_memory;

        word (*read_data)(word address);
        void (*write_data)(word address, word data);

    // Enumerators

    enum class MATH_OP
    {
        ADD = 0,
        SUB
    };

    enum class CONTROL_BIT
    {
        ZERO = 0,
        CARRY,
        OVERFLOW,
        NEGATIVE
    };

    // Fetch -> Decode -> Execute

    void nextInstruction();

    void control_set(CPU::CONTROL_BIT bit);
    void control_clear(CPU::CONTROL_BIT bit);
    bool control_get(CPU::CONTROL_BIT bit);

    void setFlagsLoadData();

    void performCompare(word operand);
    void performMathOperation(CPU::MATH_OP op, word operand);

    public:

    /**
     * Sets the CPU to a known state
     */
    void reset();

    /**
     * Attach the program memory to the CPU
     */
    void attach_program_memory(byte* memory);

    void attachDataReadHandle(word (*func)(word address));
    void attachDataWriteHandle(void (*func)(word address, word data));

    /**
     * Executes a single CPU instruction
     */
    int step();
};