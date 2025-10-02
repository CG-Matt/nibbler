#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <vector>
#include <cstdlib>
#include <raylib.h>
#include "colors.hpp"
#include "translations.hpp"
#include "cpu.hpp"
#include "mem_monitor.hpp"
#include "string_parser.hpp"
#include "defines.hpp"
#include "graphics.hpp"

#define UI_FONT_SIZE 14

static std::string g_filename;

// Some ideas
// Press 'S' to step
// Press 'H' for help
// Press 'R' to reset the CPU
// Press 'P' to play (i.e. run)

// Status command will be removed as status will always show on screen
// Display command will also be removed as it will be displayed on screen
//

void AwaitBinaryFile()
{
    const char* message = "Please drag and drop the binary file to execute";

    while(!WindowShouldClose())
    {
        BeginDrawing();
        {
            // Draw Background
            ClearBackground(DARK_OFF_BLACK);

            // Draw message
            DrawText(message, (GetScreenWidth() - MeasureText(message, UI_FONT_SIZE * 2)) / 2, (GetScreenHeight() - GetFontDefault().baseSize) / 2, UI_FONT_SIZE * 2, OFF_WHITE);

            // Check for file dropped
            if(IsFileDropped())
            {
                FilePathList droppedFiles = LoadDroppedFiles();

                // Only process the first file as we should only load 1 file
                g_filename = droppedFiles.paths[0];

                UnloadDroppedFiles(droppedFiles);

                break;
            }
        }
        EndDrawing();
    }
}

void InvalidBinaryFile()
{
    const char* message = "Unable to load binary file to run";

    while(!WindowShouldClose())
    {
        BeginDrawing();
        {
            // Draw Background
            ClearBackground(DARK_OFF_BLACK);

            // Draw Error Text
            DrawText(message, (GetScreenWidth() - MeasureText(message, UI_FONT_SIZE * 2)) / 2, (GetScreenHeight() - GetFontDefault().baseSize) / 2, UI_FONT_SIZE * 2, OFF_WHITE);
        }
        EndDrawing();
    }

    CloseWindow();
}

int main(void)
{
    // Setup raylib window
    InitWindow(Graphics::GetWindowWidth(), Graphics::GetWindowHeight(), "CEMU");
    SetTargetFPS(60);

    // Load font
    Graphics::LoadFontMono("fonts/PressStart2P-Regular.ttf");

    // Set up memory for the CPU
    byte program_memory[0x100];
    word data_memory[0x100];

    // Initialised the memory handler
    MemoryHandler::init(data_memory, sizeof(data_memory));

    // Set up the CPU
    CPU processor;
    processor.attach_program_memory(program_memory);
    processor.attachDataReadHandle(MemoryHandler::readData);
    processor.attachDataWriteHandle(MemoryHandler::writeData);
    processor.reset();

    // Await valid executable file
    AwaitBinaryFile();

    if(WindowShouldClose())
    {
        CloseWindow();
        return 1;
    }

    // Open and read in binary to execute
    std::ifstream program_file(g_filename, std::ios::binary);

    if(!program_file)
    {
        InvalidBinaryFile();
        std::printf("Unable to open program file '%s'\n", g_filename.c_str());
        return 1;
    }
    else
    {
        program_file.read((char*)program_memory, sizeof(program_memory));
        program_file.close();
        std::printf("Program data loaded successfully\n");
    }

    while(!WindowShouldClose())
    {
        // Set up screen data

        if(IsKeyPressed(KEY_R))
            processor.reset();

        if(IsKeyPressed(KEY_S))
            processor.step();

        // Draw
        BeginDrawing();
        {
            // Draw Background
            ClearBackground(DARK_OFF_BLACK);

            // Draw Menu Bar
            Graphics::Draw::MenuBar();

            // Draw CPU Status
            Graphics::Draw::Registers(330, 30, processor.PC, processor.A, processor.IR, processor.data_latch);
            
            // Draw Memory Status
            Graphics::Draw::ProgramMemory(10, 320, program_memory, processor.PC);
            Graphics::Draw::DataMemory(10, 30, data_memory);
            
            // Draw FPS for debugging            
            DrawFPS(GetScreenWidth() - 120, GetScreenHeight() - 20);
        }
        EndDrawing();
    }

    CloseWindow();

    return 0;

    // Switch to run mode in required
    // if(cmdline_args.mode == Mode::RUN)
    // {
    //     return RunMode(processor, program_memory, sizeof(program_memory), cmdline_args.executable_name);
    // }

    std::printf("4-Bit CPU Emulator by CG-Matt\n");

    // Setup command parser
    CommandParser::setup();

    std::string user_input;
    Command command;
    std::vector<std::string_view> args;

    while(1)
    {
        switch(command)
        {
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

            case Command::RUN:
                while(processor.step());

                // Print message to signal end of execution
                std::printf("Execution of program finished.\n");
                break;

            case Command::BREAKPOINT:
                std::printf("TODO: Implement breakpoint command");
                break;
        }
    }

    return 0;
}