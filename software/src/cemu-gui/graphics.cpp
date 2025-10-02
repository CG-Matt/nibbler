#include "graphics.hpp"
#include <colors.hpp>

namespace Graphics
{
    static Font mono_font;
    static constexpr int UI_FONT_SIZE = 14;
    static constexpr int WINDOW_WIDTH = 1200;
    static constexpr int WINDOW_HEIGHT = 675;
}

#include <cstdio>
static const char* toHex(byte data, bool prefix = false)
{
    static char buf[5];
    if(prefix)
    {
        buf[0] = '0'; buf[1] = 'x';
        snprintf(buf + 2, sizeof(buf - 2), "%02hhX", data);
    }
    else
        snprintf(buf, sizeof(buf), "%02hhX", data);
    return buf;
}

static const char* toHexSmall(word data, bool prefix = false)
{
    static char buf[5];
    if(prefix)
    {
        buf[0] = '0'; buf[1] = 'x';
        snprintf(buf + 2, sizeof(buf - 2), "%hhX", data);
    }
    else
        snprintf(buf, sizeof(buf), "%hhX", data);
    return buf;
}

namespace Graphics
{
    namespace Draw
    {
        static void RegisterBackground(int x, int y, int width, int height)
        {
            Rectangle rec;

            rec.x = x - 5;
            rec.y = y - 5;
            rec.width = width + 10;
            rec.height = height + 10;

            DrawRectangle(x - 5, y - 5, width + 10, height + 10, OFF_BLACK);
            
            DrawRectangleLinesEx(rec, 3, BORDER_BLUE);
        }

        static void Register(int x, int y, const char* title, const char* data)
        {
            TextMono(title, x, y);
            RegisterBackground(x, y + GetFontMonoHeight() + 10, 80, GetFontMonoHeight());
            TextMono(data, x, y + GetFontMonoHeight() + 10 + 1);
        };
    };
};

void Graphics::LoadFontMono(const char* path)
{
    mono_font = LoadFont(path);
}

const Font& Graphics::GetFontMono(void) { return mono_font; }

int Graphics::GetWindowWidth(void) { return WINDOW_WIDTH; }
int Graphics::GetWindowHeight(void) { return WINDOW_HEIGHT; }

int Graphics::GetFontMonoHeight(void) { return mono_font.baseSize / 2; }

void Graphics::Draw::TextMono(const char* text, float x, float y)
{
    DrawTextEx(mono_font, text, Vector2{ .x = x, .y = y }, UI_FONT_SIZE, 1, OFF_WHITE);
}

void Graphics::Draw::MenuBar(void)
{
    DrawRectangle(0, 0, GetScreenWidth(), 24, OFF_BLACK);
}

void Graphics::Draw::ProgramMemory(int x, int y, const byte* data, byte addr)
{
    TextMono("Program Memory", x, y);

    Vector2 dims = MeasureTextEx(mono_font, "00", UI_FONT_SIZE, 1);

    constexpr int padding = 5;

    Rectangle rec;
    rec.x = x;
    rec.y = y + mono_font.baseSize / 2 + padding;
    rec.width = ((dims.x + padding) * 16) + 5;
    rec.height = (mono_font.baseSize * 16 / 2) + 5;
    DrawRectangleLinesEx(rec, 3, OFF_BLACK);

    for(int oy = 0; oy < 16; oy++)
    {
        for(int ox = 0; ox < 16; ox++)
        {
            TextMono(toHex(data[oy * 16 + ox]), x + ((dims.x + padding) * ox) + 5, y + (mono_font.baseSize * oy / 2) + (mono_font.baseSize / 2) + padding + 5);
        }
    }

    // Draw box around current PC addr
    rec.x = x + ((dims.x + padding) * (addr % 16));
    rec.y = y + (mono_font.baseSize * (addr / 16) / 2) + GetFontMonoHeight() + padding;
    rec.width = dims.x + padding + 5;
    rec.height = GetFontMonoHeight() + 5;
    DrawRectangleLinesEx(rec, 3, RED);
}

void Graphics::Draw::DataMemory(int x, int y, const word* data)
{
    TextMono("Data Memory", x, y);

    Vector2 dims = MeasureTextEx(mono_font, "0", UI_FONT_SIZE, 1);

    constexpr int padding = 5;

    Rectangle rec;
    rec.x = x;
    rec.y = y + mono_font.baseSize / 2 + padding;
    rec.width = ((dims.x + padding) * 16) + 5;
    rec.height = (mono_font.baseSize * 16 / 2) + 5;
    DrawRectangleLinesEx(rec, 3, OFF_BLACK);

    for(u8 oy = 0; oy < 16; oy++)
    {
        for(u8 ox = 0; ox < 16; ox++)
        {
            word nib;

            if(ox == 0b1110 || ox == 0b1111)
                nib = data[ox];
            else
                nib = data[oy * 16 + ox];

            TextMono(toHexSmall(nib), x + ((dims.x + padding) * ox) + 5, y + (mono_font.baseSize * oy / 2) + (mono_font.baseSize / 2) + padding + 5);
        }
    }
}

void Graphics::Draw::Registers(int x, int y, byte PC, word acc, word ins, word data)
{
    Register(x , y      , "PC"  , toHex(PC       , true));
    Register(x , y +  55, "Acc" , toHexSmall(acc , true));
    Register(x , y + 110, "Ins" , toHexSmall(ins , true));
    Register(x , y + 165, "Data", toHexSmall(data, true));
    // std::printf("CPU Status:\n");
    // std::printf("                   Hex     Dec     Bin           Extra\n");
    // std::printf("  - PC           : 0x%02hhX    %3hhu     0b%c%c%c%c%c%c%c%c\n", cpu.PC, cpu.PC, nibbleBytes(cpu.PC >> 4), nibbleBytes(cpu.PC));
    // std::printf("  - Acc          : 0x%hhX      %2hhu     0b%c%c%c%c        %hhi\n", cpu.A, cpu.A, nibbleBytes(cpu.A), makeSignedByteFromNibble(cpu.A));
    // std::printf("  - Ins          : 0x%hhX      %2hhu     0b%c%c%c%c        %s\n", cpu.IR, cpu.IR, nibbleBytes(cpu.IR), ins_str.at(cpu.IR));
    // std::printf("  - Data         : 0x%hhX      %2hhu     0b%c%c%c%c        %hhi\n", cpu.data_latch, cpu.data_latch, nibbleBytes(cpu.data_latch), makeSignedByteFromNibble(cpu.data_latch));
    // std::printf("  - Control\n");
    // std::printf("      - Zero     : %s\n", cpu.C & 0b0001 ? "Set" : "Clear");
    // std::printf("      - Carry    : %s\n", cpu.C & 0b0010 ? "Set" : "Clear");
    // std::printf("      - Overflow : %s\n", cpu.C & 0b0100 ? "Set" : "Clear");
    // std::printf("      - Negative : %s\n", cpu.C & 0b1000 ? "Set" : "Clear");
}