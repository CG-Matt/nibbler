#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include "string_parser.hpp"

int ParseArguments(Arguments& args, int argc, char** argv)
{
    // Setup output struct
    args.mode = Mode::INVALID;

    for(int i = 0; i < argc; i++)
    {
        std::string_view arg(argv[i]);

        // No need to check for a minimum length of 1 as length of 0 is not possible

        if(arg.front() == '-')
        {
            if(arg.length() < 2)
            {
                fprintf(stderr, "ERROR: No argument provided after argument marker.\n");
                return 0;
            }

            arg.remove_prefix(1);

            if(arg.front() != '-')
            {
                // We are dealing with a single character argument.
                fprintf(stderr, "TODO: Single character arguments.\n");
                exit(EXIT_FAILURE);
            }

            // We are dealing with word arguments

            // Remove the '--' at the beginning
            arg.remove_prefix(1);

            if(arg == "debug")
            {
                if(args.mode != Mode::INVALID){ fprintf(stderr, "ERROR: Mode set more than once.\n"); return false; }
                args.mode = Mode::DEBUG;
                continue;
            }
        
            if(arg == "run")
            {
                // Set mode to run
                if(args.mode != Mode::INVALID){ fprintf(stderr, "ERROR: Mode set more than once.\n"); return false; }
                args.mode = Mode::RUN;

                // Look for name of executable to run
                if(i + 1 >= argc){ fprintf(stderr, "ERROR: Not enough arguments provided.\n"); return false; }
                args.executable_name = argv[i + 1];
                i++;

                continue;
            }

            fprintf(stderr, "ERROR: Unknown argument '--%.*s'\n", (int)arg.length(), arg.data());
            return false;
        }
        else
        {
            fprintf(stderr, "ERROR: Unknown argument '%.*s'\n", (int)arg.length(), arg.data());
            return false;
        }
    }

    return true;
}

//
//  --- Command Parser Local Variables and Functions ---
//

static Command last_command;

/**
 * Split a string into substrings with a seprator of some amount or space characters
 */
static void SplitString(std::vector<std::string_view>& dest, std::string_view input)
{
    size_t offset = 0;
    size_t size = 0;

    for(size_t i = 0; i < input.length(); i++)
    {
        char c = input.at(i);

        if(c != ' ')
            size++;
        else
        {
            if(size != 0)
            {
                dest.emplace_back(input.data() + offset, size);
                offset += size;
                size = 0;
            }
            offset++;
        }
    }

    if(size != 0)
        dest.emplace_back(input.data() + offset, size);
}

static int ParseCommand(Command& cmd, std::string_view cmd_str)
{
    if(cmd_str == "exit")
    {
        cmd = Command::EXIT;
        return true;
    }
    if(cmd_str == "help")
    {
        cmd = Command::HELP;
        return true;
    }
    if(cmd_str == "reset")
    {
        cmd = Command::RESET;
        return true;
    }
    if(cmd_str == "status")
    {
        cmd = Command::STATUS;
        return true;
    }
    if(cmd_str == "lp")
    {
        cmd = Command::LOAD_PROGRAM;
        return true;
    }
    if(cmd_str == "show")
    {
        cmd = Command::DISPLAY_MEMORY;
        return true;
    }
    if(cmd_str == "step")
    {
        cmd = Command::STEP;
        return true;
    }
    if(cmd_str == "run")
    {
        cmd = Command::RUN;
        return true;
    }
    if(cmd_str == "bp")
    {
        cmd = Command::BREAKPOINT;
        return true;
    }

    fprintf(stderr, "ERROR: Unknown command: %.*s\n", (int)cmd_str.length(), cmd_str.data());
    return false;
}

//
//  --- Command Parser Public Functions ---
//

void CommandParser::setup(void)
{
    last_command = Command::INVALID;
}

int CommandParser::parse(Command& cmd, std::vector<std::string_view>& args, std::string_view input)
{
    if(input.empty())
    {
        if(last_command == Command::STEP)
        {
            cmd = Command::STEP;
            return true;
        }
        else
        {
            std::fprintf(stderr, "Please provide a command to execute.\n");
            return false;
        }
    }

    // Remove anything that may have previously been in the arguments list
    args.clear();

    // Parse in new command arguments
    SplitString(args, input);

    // Check if the arguments list is empty, [this can happen if the user input is only space characters]
    if(args.empty())
    {
        std::fprintf(stderr, "Please provide a command to execute.\n");
        return false;
    }

    // Extract command from arguments
    std::string_view command_str = args.front();
    args.erase(args.begin());

    // Parse command_str into an enum value
    if(!ParseCommand(cmd, command_str)) return false;

    // Set up last command field
    last_command = cmd;

    return true;
}