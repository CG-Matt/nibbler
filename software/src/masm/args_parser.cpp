#include <cstdio>
#include "args_parser.hpp"

int ParseArguments(Arguments& args, int argc, char** argv)
{
    // Setup output struct
    args.input_path = nullptr;
    args.output_path = nullptr;

    for(int i = 0; i < argc; i++)
    {
        const char* arg = argv[i];
        const char* cursor = arg;

        // No need to check for a minimum length of 1 as length of 0 is not possible
        if(*cursor++ != '-')
        {
            std::fprintf(stderr, "ERROR: Unknown argument '%s'\n", arg);
            return false;
        }

        if(!*cursor)
        {
            std::fprintf(stderr, "ERROR: No argument provided after '-'.\n");
            return false;
        }

        if(*cursor == '-')
        {
            // We are dealing with word arguments
            std::fprintf(stderr, "ERROR: Unknown argument '%s'\n", arg);
            return false;
        }

        // Ensure command is only 1 character long
        if(*(cursor + 1))
        {
            std::fprintf(stderr, "ERROR: Unknown argument '%s'\n", arg);
            return false;
        }

        switch(*cursor)
        {
            case 'i':
                if(args.input_path)
                {
                    std::fprintf(stderr, "ERROR: Input file defined multiple times.\n");
                    return false;
                }
                // # TODO: Check if there is another argument after this one
                args.input_path = argv[++i];
                break;

            case 'o':
                if(args.output_path)
                {
                    std::fprintf(stderr, "ERROR: Output file defined multiple times.\n");
                    return false;
                }
                // # TODO: Check if there is another argument after this one
                args.output_path = argv[++i];
                break;

            default:
                std::fprintf(stderr, "ERROR: Unknown argument '%s'\n", arg);
                return false;
        }
    }

    return true;
}