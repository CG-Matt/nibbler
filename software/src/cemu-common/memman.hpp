#pragma once

#include "vardef.hpp"

/**
 * This file provides a memory manager which provides an interface for the CPU to access memory.
 * In a physical circuit this would be replaced by circuitry to switch between different memory locations.
 * This class allows to switch between different banks of memory on the 4-bit address bus.
 */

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