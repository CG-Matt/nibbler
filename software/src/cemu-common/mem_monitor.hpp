#pragma once

#include "vardef.hpp"

/**
 * Used to interface between the 16 addresses available to the CPU and the different banks
 */
namespace MemoryHandler
{
    /**
     * Initialise the memory handler
     */
    void init(word* memory, size_t size);

    /**
     * Zero initialises all memory
     */
    void clearMemory(void);

    word readData(word address);
    void writeData(word address, word data);

    /**
     * Returns a read-only pointer to the internal data buffer
     */
    const word* getData(void);
};