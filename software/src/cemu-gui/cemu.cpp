#include <string>
#include <vector>
#include <cstdlib>
#include <raylib.h>
#include "colors.hpp"
#include "translations.hpp"
#include "cpu.hpp"
#include "memman.hpp"
#include "defines.hpp"
#include "graphics.hpp"
#include "fileio.hpp"

#define UI_FONT_SIZE 14

static std::string g_filename;

// Some ideas
// Press 'S' to step
// Press 'H' for help
// Press 'R' to reset the CPU
// Press 'P' to play (i.e. run)

// Status command will be removed as status will always show on screen
// Display command will also be removed as it will be displayed on screen
// Make a 'help' menu that is on screen to let user know how to use the program
// Add support for running the program at a specific speed
// Add support for breakpoints

static void AwaitBinaryFile()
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
    ReadInBinaryFile(g_filename, program_memory, sizeof(program_memory));
    std::puts("Program data loaded successfully");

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
}