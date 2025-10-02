#include "instructions.hpp"
#include "fileio.hpp"

int main(int argc, char** argv)
{
    if(argc < 2)
    {
        std::puts("Please provided a destination for the binary executable file.");
        return 1;
    }

    // Program
    byte program_data[] =
    {
        HINS_LDI | 0b0001,
        HINS_STO | 0b0000,
        HINS_ADDI | 0b1110,
        HINS_STO | 0b0001,
        HINS_LJMP | 0b1111
    };

    WriteOutBinaryFile(argv[1], program_data, sizeof(program_data), 0x100);
}