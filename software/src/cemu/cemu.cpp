#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
#include "translations.hpp"
#include "cpu.hpp"
#include "mem_monitor.hpp"
#include "string_parser.hpp"
#include "defines.hpp"
#include "fileio.hpp"

#define nibbleBytes(nib) ((nib) & 0b1000 ? '1' : '0'), ((nib) & 0b0100 ? '1' : '0'), ((nib) & 0b0010 ? '1' : '0'), ((nib) & 0b0001 ? '1' : '0')

static i8 makeSignedByteFromNibble(u8 nib)
{
    return nib > 0b0111 ? (i8)(nib | 0b11110000) : (i8)nib;
}

static void printCPUStatus(const CPU& cpu)
{
    std::printf("CPU Status:\n");
    std::printf("                   Hex     Dec     Bin           Extra\n");
    std::printf("  - PC           : 0x%02hhX    %3hhu     0b%c%c%c%c%c%c%c%c\n", cpu.PC, cpu.PC, nibbleBytes(cpu.PC >> 4), nibbleBytes(cpu.PC));
    std::printf("  - Acc          : 0x%hhX      %2hhu     0b%c%c%c%c        %hhi\n", cpu.A, cpu.A, nibbleBytes(cpu.A), makeSignedByteFromNibble(cpu.A));
    std::printf("  - Ins          : 0x%hhX      %2hhu     0b%c%c%c%c        %s\n", cpu.IR, cpu.IR, nibbleBytes(cpu.IR), ins_str.at(cpu.IR));
    std::printf("  - Data         : 0x%hhX      %2hhu     0b%c%c%c%c        %hhi\n", cpu.data_latch, cpu.data_latch, nibbleBytes(cpu.data_latch), makeSignedByteFromNibble(cpu.data_latch));
    std::printf("  - Control\n");
    std::printf("      - Zero     : %s\n", cpu.C & 0b0001 ? "Set" : "Clear");
    std::printf("      - Carry    : %s\n", cpu.C & 0b0010 ? "Set" : "Clear");
    std::printf("      - Overflow : %s\n", cpu.C & 0b0100 ? "Set" : "Clear");
    std::printf("      - Negative : %s\n", cpu.C & 0b1000 ? "Set" : "Clear");
}

static int RunMode(CPU& cpu, byte* program_memory, size_t memory_size, const char* executable_path)
{
    // Set up processor for execution
    cpu.reset();

    // Load executable into program memory
    ReadInBinaryFile(executable_path, program_memory, memory_size);

    // Execute program
    while(cpu.step());

    // Print message to signal end of execution
    std::printf("Execution of program finished.\n");

    // Print status message
    printCPUStatus(cpu);

    return EXIT_SUCCESS;
}

static void DebugMode(CPU& cpu, byte* program_memory, size_t memory_size)
{
    std::printf("4-Bit CPU Emulator by CG-Matt\n");

    // Setup command parser
    CommandParser::setup();

    std::string user_input;
    Command command;
    std::vector<std::string_view> args;

    while(1)
    {
        // Print cursor message and await user input
        std::printf(":");
        std::getline(std::cin, user_input);

        // If we encounter an error parsing, message will already be printed so just loop
        if(!CommandParser::parse(command, args, user_input)) continue;

        // Exit program if the exit command is selected
        if(command == Command::EXIT) break;

        switch(command)
        {
            case Command::INVALID:
                std::fprintf(stderr, "Unreachable code: switch(command), case Command::INVALID.\n");
                break;

            case Command::EXIT:
                std::fprintf(stderr, "Unreachable code: switch(command), case Command::EXIT.\n");
                break;

            case Command::HELP:
                std::printf("Commands:\n");
                // std::printf("    bp <name>               Load the program with called name.bin into memory.\n");
                std::printf("    exit                    Exit this program.\n");
                std::printf("    help                    Display this message.\n");
                std::printf("    lp <name>               Load the program with called name.bin into memory.\n");
                std::printf("    reset                   Restore the CPU to a known state.\n");
                std::printf("    run                     Execute program until a breakpoint is hit or the program ends.\n");
                std::printf("    show {data|program}     Show the data currently in data or program memory.\n");
                std::printf("    status                  Display the state of the CPU on screen.\n");
                std::printf("    step [<steps>]          Execute 1 instruction on the CPU or steps instructions if provided.\n");
                break;

            case Command::RESET:
                cpu.reset();
                printf("CPU has been reset\n");
                break;

            case Command::STATUS:
                printCPUStatus(cpu);
                break;

            case Command::LOAD_PROGRAM:
                if(args.empty())
                {
                    std::printf("Please provide the name of the program binary to load.\n");
                }
                else
                {
                    std::string path = "programs/" + std::string(args.front()) + ".bin";

                    try {
                        ReadInBinaryFile(path, program_memory, memory_size);
                    }
                    catch(const std::runtime_error& e) {
                        std::printf("Unable to open binary file: %s\n", path.c_str());
                    }

                    std::printf("Program data loaded successfully\n");
                }
                break;

            case Command::DISPLAY_MEMORY:
                if(args.empty())
                {
                    std::printf("Please provide what you would like to show\n");
                }
                else
                {
                    if(args.front() == "program")
                    {
                        for(size_t i = 0; i < 0x100; i += 16)
                        {
                            std::printf("%02zX:", i);
                            for(size_t j = 0; j < 16; j++)
                            {
                                std::printf(" %02X", program_memory[i+j]);
                            }
                            std::printf("\n");
                        }
                    }
                    else if(args.front() == "data")
                    {
                        for(size_t i = 0; i < 0x100; i += 16)
                        {
                            std::printf("%02zX:", i);
                            for(size_t j = 0; j < 16; j++)
                            {
                                if(j == 0b1110 || j == 0b1111)
                                    std::printf(" %X", MemoryHandler::getData()[j]);
                                else
                                    std::printf(" %X", MemoryHandler::getData()[i+j]);
                            }
                            std::printf("\n");
                        }
                    }
                    else
                    {
                        std::printf("Unknown data to show '%.*s'\n", (int)args.front().length(), args.front().data());
                    }
                }
                break;

            case Command::STEP:
                if(args.empty())
                {
                    cpu.step();
                    std::printf("Stepped CPU\n");
                }
                else
                {
                    int step_count = std::stoi(std::string(args.front()));
                    int step = step_count;

                    if(step_count < 0)
                    {
                        std::printf("ERROR: Must provided a positive number as step count.\n");
                        break;
                    }

                    while(step)
                    {
                        step--;
                        if(!cpu.step()) break;
                    }

                    if(!step)
                        std::printf("Stepped CPU %i times.\n", step_count);
                    else
                        std::printf("Stepped CPU %i times before execution finished.\n", step_count - step);
                }
                break;

            case Command::RUN:
                while(cpu.step());

                // Print message to signal end of execution
                std::printf("Execution of program finished.\n");
                break;

            case Command::BREAKPOINT:
                std::printf("TODO: Implement breakpoint command");
                break;
        }
    }
}

int main(int argc, char** argv)
{
    Arguments cmdline_args;

    // Exit early if error occurs parsing arguments
    if(!ParseArguments(cmdline_args, argc - 1, argv + 1)) return 1;

    // MAKE A USAGE PROMPT

    if(cmdline_args.mode == Mode::INVALID)
    {
        fprintf(stderr, "ERROR: Please select a mode to run this program in.\n");
        return 1;
    }

    CPU processor;
    byte program_memory[0x100];
    word data_memory[0x100];

    // Initialised the memory handler
    MemoryHandler::init(data_memory, sizeof(data_memory));

    processor.attach_program_memory(program_memory);
    processor.attachDataReadHandle(MemoryHandler::readData);
    processor.attachDataWriteHandle(MemoryHandler::writeData);
    processor.reset();

    // Switch to run mode in required
    if(cmdline_args.mode == Mode::RUN)
        return RunMode(processor, program_memory, sizeof(program_memory), cmdline_args.executable_name);

    DebugMode(processor, program_memory, sizeof(program_memory));

    return 0;
}