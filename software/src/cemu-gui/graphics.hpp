#pragma once

#include <raylib.h>
#include "vardef.hpp"

namespace Graphics
{
    // Initialisation Functions

    void LoadFontMono(const char* path);

    // Getter Functions
    const Font& GetFontMono(void);

    int GetFontMonoHeight(void);

    int GetWindowWidth(void);
    int GetWindowHeight(void);

    namespace Draw
    {
        void TextMono(const char* text, float x, float y);

        void MenuBar(void);

        void ProgramMemory(int x, int y, const byte* data, byte addr);

        void DataMemory(int x, int y, const word* data);

        void Registers(int x, int y, byte PC, word acc, word ins, word data);
    };
};