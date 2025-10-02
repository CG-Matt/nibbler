#pragma once

#include <vector>
#include <string_view>
#include "defines.hpp"

enum class Mode
{
    INVALID = 0,
    DEBUG,
    RUN
};

// These are the valid modes that the program can operate in

struct Arguments
{
    Mode mode;
    const char* executable_name;
};

/**
 * Parse arguments passed in on the command line and return the selected options in the `args` struct.
 * @return 1 if successful, 0 otherwise.
 */
int ParseArguments(Arguments& args, int argc, char** argv);

namespace CommandParser
{
    /**
     * Setup the internal state of the command parser to begin parsing arguments
     */
    void setup(void);

    /**
     * Parse command and its arguments passed into the program.
     * @param command_dest Destination for the parsed command.
     * @param args_dest Destination for the parsed command arguments.
     * @param input The input string to parse.
     * @return 1 if successful, 0 otherwise.
     */
    int parse(Command& command_dest, std::vector<std::string_view>& args_dest, std::string_view input);
};