#include "mem_monitor.hpp"

namespace MemoryHandler
{
    static word* memory;                    // The full memory space
    static size_t memory_size;              // Size of the memory space
    static word* view;                      // The current page address
};

void MemoryHandler::init(word* data, size_t size)
{
    // Assign local variables
    memory = data;
    view = data;
    memory_size = size;

    // Clear upper nibble of all memory locations but not lower nibble to simulate memory being randomised when the CPU starts
    for(size_t i = 0; i < memory_size; i++)
        memory[i] &= 0b00001111;
}

void MemoryHandler::clearMemory(void)
{
    for(size_t i = 0; i < memory_size; i++)
        memory[i] = 0;
}

word MemoryHandler::readData(word addr)
{
    // These memory locations are preserved between page changes
    if(addr == 0b1110) return memory[0b1110];
    if(addr == 0b1111) return memory[0b1111];

    // Otherwise return the memory from the current view
    return view[addr];
}

void MemoryHandler::writeData(word addr, word data)
{
    // Writing to preserved memory location
    if(addr == 0b1110) memory[0b1110] = data;

    // Change current page in data memory
    if(addr == 0b1111)
    {
        memory[0b1111] = data;
        view = memory + (16 * data);
    }

    // Otherwise write to memory as normal
    view[addr] = data;
}

const word* MemoryHandler::getData(void)
{
    return memory;
}