#include <cstdio>
#include <cstdlib>
#include "args_parser.hpp"
#include "parser.hpp"

// Global Variables
static char* g_executable_name = nullptr;

void ExitUsage(void)
{
    std::printf("usage: %s [<option> ...]\n", g_executable_name);
    std::printf("  option:\n");
    std::printf("    -i <path>   Path to the input file      [Required]\n");
    std::printf("    -o <path>   Path to the output file     [Required]\n");

    exit(EXIT_FAILURE);
}

int main(int argc, char** argv)
{
    // Set global executable name
    g_executable_name = argv[0];

    // Parse command line arguments
    Arguments args;
    if(!ParseArguments(args, argc - 1, argv + 1)) ExitUsage();

    // Exit if input file not provided
    if(!args.input_path)
    {
        std::fprintf(stderr, "ERROR: No input path provided.\n");
        ExitUsage();
    }

    // Exit if output file not provided
    if(!args.output_path)
    {
        std::fprintf(stderr, "ERROR: No output path provided.\n");
        ExitUsage();
    }

    // Open input file for reading
    FILE* input_file = fopen(args.input_path, "r");

    // Check that the file opened successfully
    if(!input_file)
    {
        std::printf("Unable to open file '%s'.\n", args.input_path);
        return 1;
    }

    // Initialise the parser
    Parser::init();

    // Parse input file
    Parser::ParseFile(input_file);

    // Close input file
    fclose(input_file);

    // Exit early if an error occured
    if(Parser::HasError()) return 1;

    // Open output file to write image to
    FILE* output_file = fopen(args.output_path, "w");

    // Check that the file opened successfully
    if(!input_file)
    {
        std::printf("Unable to open file '%s'.\n", args.output_path);
        return 1;
    }

    // Export image to the file
    Parser::ExportImage(output_file);

    // Close the file
    fclose(output_file);

    // Exit with error if an error occured
    if(Parser::HasError()) return 1;
}