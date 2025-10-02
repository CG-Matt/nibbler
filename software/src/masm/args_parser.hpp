#pragma once

struct Arguments
{
    const char* input_path;
    const char* output_path;
};

/**
 * Parse arguments passed in on the command line and return the selected options in the `args` struct.
 * @return 1 if successful, 0 otherwise.
 */
int ParseArguments(Arguments& args, int argc, char** argv);