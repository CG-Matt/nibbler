#pragma once

namespace Parser
{
    /**
     * Initialises internal valeus for the parser
     */
    void init(void);

    /**
     * Parses the provided input file into a list of tokens
     */
    void ParseFile(FILE* input_file);

    /**
     * Exports the list of generated tokens as a binary file
     */
    void ExportBinary(FILE* output_file);

    /**
     * Exports the list of generated tokens to an image file
     */
    void ExportImage(FILE* output_file);

    /**
     * Returns if the parser encountered an error or not.
     */
    bool HasError(void);
};