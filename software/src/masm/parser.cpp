#include <cstdarg>
#include <string>
#include <string_view>
#include <vector>
#include <unordered_map>
#include <instructions.hpp>
#include "utils.hpp"
#include "parser.hpp"

//  --- LOCAL DEFINES --- 

constexpr size_t LABEL_SIZE = 8;            // Number of columns to dedicate to labels
constexpr size_t INS_SIZE   = 8;            // Number of columns to dedicate to instructions
constexpr size_t ARG_SIZE   = 8;            // Number of columns to dedicate to instruction arguments

// Size of buffer needed to be allocated for parsing input
constexpr size_t BUF_SIZE = (LABEL_SIZE > INS_SIZE ? LABEL_SIZE : INS_SIZE > ARG_SIZE ? INS_SIZE : ARG_SIZE) + 1;

//  --- LOCAL STRUCTS ---

struct Token { size_t value; };

struct Label
{
    size_t line;                            // The line in the input file at which this label appeared
    size_t offset;                          // Offset into the binary file which this label points to
    char identifier[LABEL_SIZE];            // The name of the label
};

//  --- GLOBAL VARIABLES ---

static const std::unordered_map<std::string_view, byte> ins_map =
{
    {"sto     ", INS_STO  },
    {"stc     ", INS_STC  },
    {"ld      ", INS_LD   },
    {"ldi     ", INS_LDI  },
    {"add     ", INS_ADD  },
    {"addi    ", INS_ADDI },
    {"sub     ", INS_SUB  },
    {"subi    ", INS_SUBI },
    {"and     ", INS_AND  },
    {"or      ", INS_OR   },
    {"xor     ", INS_XOR  },
    {"cmp     ", INS_CMP  },
    {"jz      ", INS_JZ   },
    {"jnz     ", INS_JNZ  },
    {"jmp     ", INS_JMP  },
    {"ljmp    ", INS_LJMP }
};

namespace Parser
{
    // Local variables

    static FILE* input_file;                            // Global pointer to current working file
    static size_t line_number;                          // Current line number in input file
    static std::vector<Token> tokens;                   // List of current tokens
    static std::vector<Label> labels;                   // List of all generated labels
    static std::vector<Label> to_resolve;               // List of labels that need resolving
    static std::string line;                            // Buffer for current line
    static char read_buffer[BUF_SIZE];                  // Buffer to store data read in from the file
    static size_t read_buffer_idx;                      // Index into the read bufffer
    static bool has_error;                              // Keeps track of if the parser has encountered an error

    // Local functions

    static void Error(const char* fmt, ...);            // Print a parser error to stderr and set error flag
    static void Error(size_t ln, const char* fmt, ...); // Print a parser error to stderr with provided line number and set error flag
    static bool GetNextLine(void);                      // Load in data from the next line of the input file
    static int ParseLabel(void);                        // Parse label data from input line
}

/**
 * Loads the next line of the input file into the `line` buffer.
 * @return `true` if a new line is reached, `false` if stopped on `EOF`.
 */
static bool Parser::GetNextLine()
{
    // Clear current line buffer
    line.clear();

    // Increment line number
    line_number++;

    while(true)
    {
        int c = fgetc(input_file);
        switch(c)
        {
            case '\n': return true;
            case EOF: return false;

            case '\r': break;
            
            default:
                Parser::line += (char)c;
                break;
        }
    }
}

void Parser::Error(const char* fmt, ...)
{
    // Set error flag
    has_error = true;

    // Print error prefix
    std::fprintf(stderr, "ERROR: ");
    
    // Print error message
    va_list args;
    va_start(args, fmt);
    std::vfprintf(stderr, fmt, args);
    va_end(args);

    // Print line number
    std::fprintf(stderr, " [Line: %zu]\n", line_number);
}

void Parser::Error(size_t ln, const char* fmt, ...)
{
    // Set error flag
    has_error = true;

    // Print error prefix
    std::fprintf(stderr, "ERROR: ");
    
    // Print error message
    va_list args;
    va_start(args, fmt);
    std::vfprintf(stderr, fmt, args);
    va_end(args);

    // Print line number
    std::fprintf(stderr, " [Line: %zu]\n", ln);
}

/**
 * Parse the recieved buffer into a label.
 * @return 1 if succesful, 0 if no label was found, -1 if an error occured
 */
static int Parser::ParseLabel(void)
{
    // Reset label index
    read_buffer_idx = 0;

    enum class ParseState
    {
        LOOKING_BEGIN,
        LOOKING_END,
        PARSED
    };

    ParseState state = ParseState::LOOKING_BEGIN;
    
    // We can assume that `line` will be at least `LABEL_SIZE` bytes long
    for(size_t i = 0; i < LABEL_SIZE; i++)
    {
        char c = line.at(i);

        // Mark label as finished
        if(c == ':')
        {
            switch(state)
            {
                case ParseState::LOOKING_END:
                    // Null-terminate data in buffer
                    read_buffer[read_buffer_idx] = '\0';
                    break;

                case ParseState::LOOKING_BEGIN:
                    Parser::Error("Label must contain an identifier.");
                    return -1;

                case ParseState::PARSED:
                    Parser::Error("Label cannot contain a ':' character.");
                    return -1;
            }

            // Change state to PARSED
            state = ParseState::PARSED;
            continue;
        }

        // Skip whitespace
        if(c == ' ')
        {
            if(state != ParseState::LOOKING_END) continue;

            Parser::Error("Label cannot contain space characters.");
            return -1;
        }

        // Change state
        state = ParseState::LOOKING_END;

        // Add character to buffer
        read_buffer[read_buffer_idx++] = c;
    }

    switch(state)
    {
        case ParseState::LOOKING_END:
            Parser::Error("Label must end with a ':' character.");
            return -1;
        
        case ParseState::LOOKING_BEGIN:
            return 0;

        case ParseState::PARSED:
            return 1;
    }

    std::printf("Unreachable: ParseLabel.\n");
    return -1;
}

void Parser::init()
{
    input_file = nullptr;
    line_number = 0;
    read_buffer_idx = 0;
    has_error = false;
}

void Parser::ParseFile(FILE* in)
{
    // Set up internal variables
    input_file = in;
    has_error = false;

    // First pass will parse tokens
    while(1)
    {
        // # TODO: This make wont work cuz there may be data still in the buffer even when EOF is reached
        // Exit loop if EOF is reached
        if(!GetNextLine()) break;

        // Continue to next line if this line was empty
        if(line.size() == 0) continue;

        // This line is a comment, ignore it.
        if(line.front() == '#') continue;

        // Check for label at beginning of line
        // Check if the line has at least 8 characters
        // # TODO: Allow for shorter lines if only whitespace
        if(line.size() < LABEL_SIZE)
        {
            Parser::Error("Line is too short, a minimum of %zu characters is required.", LABEL_SIZE);
            return;
        }

        // # TODO: Should check for duplicate labels
        int status = ParseLabel();

        if(status < 0)
        {
            has_error = true;
            return;
        }

        if(status > 0)
        {
            Label lab;

            lab.line = line_number;
            lab.offset = tokens.size();

            Util::strCopy(lab.identifier, read_buffer);

            labels.push_back(lab);
        }

        // Continue to the next line if the rest of the line is empty
        if((line.size() - LABEL_SIZE) == 0) continue;

        if((line.size() - LABEL_SIZE) < INS_SIZE)
        {
            Parser::Error("Line is too short, instruction expected.");
            return;
        }

        if((line.size() - LABEL_SIZE - INS_SIZE) == 0)
        {
            Parser::Error("Line is too short, argument expected.");
            return;
        }

        // Copy instruction into read buffer
        for(size_t i = 0; i < INS_SIZE; i++)
            read_buffer[i] = line.at(LABEL_SIZE + i);

        read_buffer[INS_SIZE] = '\0';

        // Check if instruction is a valid one and get its opcode
        if(ins_map.find(read_buffer) == ins_map.end())
        {
            Parser::Error("Unknown instruction '%s'.", read_buffer);
            return;
        }

        byte opcode = ins_map.at(read_buffer);

        // Copy argument into read buffer
        for(size_t i = 0; LABEL_SIZE + INS_SIZE + i < line.size(); i++)
            read_buffer[i] = line.at(LABEL_SIZE + INS_SIZE + i);

        read_buffer[line.size() - LABEL_SIZE - INS_SIZE] = '\0';

        // Create token object which will later be moved
        Token tok{ .value = (size_t)(opcode << 4) };

        // Process token data
        switch(opcode)
        {
            case INS_JZ:
            case INS_JNZ:
            case INS_JMP:
            {
                Label lab{ .line = Parser::line_number, .offset = Parser::tokens.size(), .identifier = "" };

                // Copy over identifier
                Util::strCopy(lab.identifier, read_buffer);

                // Add label to list of unresolved labels
                to_resolve.push_back(lab);
            } break;

            default:
            {
                Util::IntType int_type = Util::isInt(read_buffer);
                ssize_t value;

                switch(int_type)
                {
                    case Util::IntType::NONE:
                        Parser::Error("Invalid instruction argument '%s' provided.", read_buffer);
                        return;

                    case Util::IntType::BIN:
                        value = std::strtol(read_buffer + 2, nullptr, 2);
                        break;

                    case Util::IntType::DEC:
                        value = std::strtol(read_buffer, nullptr, 10);
                        break;

                    case Util::IntType::HEX:
                        value = std::strtol(read_buffer + 2, nullptr, 16);
                        break;
                }

                // Check if the value fits into a 4-bit value
                if(value < -7 || value > 15)
                {
                    Parser::Error("Value '%s' is too big.", read_buffer);
                    return;
                }

                // Append the value to the token value
                tok.value |= (value & 0xF);
            } break;
        }

        Parser::tokens.push_back(tok);
    }

    // Second pass will resolve all labels
    for(const Label& lab : to_resolve)
    {
        size_t lab_idx = -1UL;

        // Check if requested label exists
        for(size_t i = 0; i < labels.size(); i++)
        {
            if(!Util::strEq(labels.at(i).identifier, lab.identifier)) continue;

            lab_idx = i;
            break;
        }

        if(lab_idx == -1UL)
        {
            Parser::Error(lab.line, "Unknown identifier '%s'.", lab.identifier);
            return;
        }

        // Get its instruction offset
        ssize_t diff = labels.at(lab_idx).offset - lab.offset;

        // # TODO: Should check if the difference is a valid value
        if(diff < -8 || diff > 7)
        {
            Parser::Error(lab.line, "Jump offset is too large: %zi.", diff);
            return;
        }

        // Insert that value into the required instruction
        tokens.at(lab.offset).value |= (diff & 0xF);
    }
}

void Parser::ExportBinary(FILE* out)
{
    has_error = false;

    u8 img_buffer[tokens.size()];

    for(size_t i = 0; i < tokens.size(); i++)
    {
        img_buffer[i] = static_cast<u8>(tokens.at(i).value);
    }

    fwrite(img_buffer, 1, tokens.size(), out);

    return;
}

void Parser::ExportImage(FILE* out)
{
    // Output tokens to the image file
    ExportBinary(out);

    // Check for any errors
    if(has_error) return;

    // Pad the binary with 0 until the image size of 256 is reached
    size_t pad_size = 256 - tokens.size();

    if(pad_size > 256)
    {
        has_error = true;
        return;
    }

    while(pad_size--) fputc(0, out);
}

bool Parser::HasError(){ return has_error; }