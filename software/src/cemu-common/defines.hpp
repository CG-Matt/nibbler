#pragma once

enum class Command
{
    INVALID = 0,
    EXIT,
    HELP,
    RESET,
    STATUS,
    LOAD_PROGRAM,
    DISPLAY_MEMORY,
    STEP,
    RUN,
    BREAKPOINT
};