#include "cpu.hpp"
#include "instructions.hpp"

#define BIT(n) (1 << n)

void CPU::reset()
{
    PC = 0x00;
    IR = 0x0;
    C  = 0x0;
    A  = 0x0;
    data_latch = 0x0;

    this->setFlagsLoadData();
}

void CPU::control_set(CPU::CONTROL_BIT bit){ C |= BIT(static_cast<word>(bit)); }
void CPU::control_clear(CPU::CONTROL_BIT bit){ C &= ~BIT(static_cast<word>(bit)); }
bool CPU::control_get(CPU::CONTROL_BIT bit){ return (C & BIT(static_cast<word>(bit))) == 1; }

void CPU::nextInstruction()
{
    this->IR = instruction_memory[PC] >> 4;
    this->data_latch = instruction_memory[PC++] & 0xF;
}

void CPU::setFlagsLoadData()
{
    !A ? control_set(CONTROL_BIT::ZERO) : control_clear(CONTROL_BIT::ZERO);
    A & BIT(3) ? control_set(CONTROL_BIT::NEGATIVE) : control_clear(CONTROL_BIT::NEGATIVE);
}

void CPU::performCompare(word operand)
{
    word result = this->A - operand;
    result == 0 ? control_set(CONTROL_BIT::ZERO) : control_clear(CONTROL_BIT::ZERO);        // Z
    A > operand ? control_set(CONTROL_BIT::CARRY) : control_clear(CONTROL_BIT::CARRY);      // C
    ((A & BIT(3)) == (operand & BIT(3))) && ((result & BIT(3)) != (A & BIT(3))) ? control_set(CONTROL_BIT::OVERFLOW) : control_clear(CONTROL_BIT::OVERFLOW); // V
    (result & BIT(3)) ? control_set(CONTROL_BIT::NEGATIVE) : control_clear(CONTROL_BIT::NEGATIVE); // N
}

void CPU::performMathOperation(CPU::MATH_OP op, word operand)
{
    //TODO: ADD IN CARRY BIT

    word A_copy = this->A;

    // Perform math operation
    switch(op)
    {
        case CPU::MATH_OP::ADD:
            this->A += operand;
            break;

        case CPU::MATH_OP::SUB:
            this->A -= operand;
            break;
    }

    // Set flags accordingly

    // C - Carry flag
    if(A & 0xF0)
    {
        switch(op)
        {
            case MATH_OP::ADD:
                control_set(CONTROL_BIT::CARRY);
                break;

            case MATH_OP::SUB:
                control_clear(CONTROL_BIT::CARRY);
                break;
        }
    }
    else
    {
        switch(op)
        {
            case MATH_OP::ADD:
                control_clear(CONTROL_BIT::CARRY);
                break;

            case MATH_OP::SUB:
                control_set(CONTROL_BIT::CARRY);
                break;
        }
    }

    // V - Overflow flag
    if(((A_copy & BIT(3)) == (operand & BIT(3))) && ((this->A & BIT(3)) != (A_copy & BIT(3))))
        control_set(CONTROL_BIT::OVERFLOW);
    else
        control_clear(CONTROL_BIT::OVERFLOW);

    // Ensure A only has bits set in the lower nibble 
    A &= 0x0F;

    setFlagsLoadData();   
}

int CPU::step()
{
    this->nextInstruction();

    switch(this->IR)
    {
        // Store & Load Operations
        case INS_STO:
            this->write_data(this->data_latch, this->A);
            break;

        case INS_STC:
            this->write_data(this->data_latch, this->C);
            break;

        case INS_LD:
            this->A = this->read_data(this->data_latch);
            this->setFlagsLoadData();
            break;

        case INS_LDI:
            this->A = this->data_latch;
            this->setFlagsLoadData();
            break;

        // Aritchmatic Operations
        case INS_ADD:
            this->performMathOperation(MATH_OP::ADD, this->read_data(this->data_latch));
            break;

        case INS_ADDI:
            this->performMathOperation(MATH_OP::ADD, this->data_latch);
            break;

        case INS_SUB:
            this->performMathOperation(MATH_OP::SUB, this->read_data(this->data_latch));
            break;

        case INS_SUBI:
            this->performMathOperation(MATH_OP::SUB, this->data_latch);
            break;

        case INS_CMP:
            this->performCompare(this->read_data(this->data_latch));
            break;

        // Logical Operations
        case INS_AND:
            A &= this->read_data(this->data_latch);
            setFlagsLoadData();
            break;

        case INS_OR:
            A |= this->read_data(this->data_latch);
            setFlagsLoadData();
            break;

        case INS_XOR:
            A ^= this->read_data(this->data_latch);
            setFlagsLoadData();
            break;

        // Jumps and calls
        case INS_JZ:
            if(control_get(CONTROL_BIT::ZERO) == 1)
            {
                if(this->data_latch & 0b1000)
                    this->PC -= (16 - this->data_latch) + 1;
                else
                    this->PC += this->data_latch - 1;
            }
            break;
        
        case INS_JNZ:
            if(control_get(CONTROL_BIT::ZERO) == 0)
            {
                if(this->data_latch & 0b1000)
                    this->PC -= (16 - this->data_latch) + 1;
                else
                    this->PC += this->data_latch - 1;
            }
            break;
        
        case INS_JMP:
            if(this->data_latch & 0b1000)
                this->PC -= (16 - this->data_latch) + 1;
            else
                this->PC += this->data_latch - 1;
            break;
        
        case INS_LJMP:
        {
            // Special instruction for CEMU to finish execution
            if(this->data_latch == 0b1111) return false;

            byte new_PC = 0;
            new_PC |= read_data(this->data_latch);
            new_PC |= (read_data(this->data_latch + 1) << 4);
            this->PC = new_PC;
        } break;
    }

    return true;
}

void CPU::attach_program_memory(byte* memory){ instruction_memory = memory; }
void CPU::attachDataReadHandle(word (*func)(word address)){ this->read_data = func; }
void CPU::attachDataWriteHandle(void (*func)(word address, word data)){ this->write_data = func; }