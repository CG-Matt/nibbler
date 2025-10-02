#pragma once

#include <string>
#include "vardef.hpp"

/**
 * Loads the binary executable file at `path` into destination.
 * Loads at most `size` bytes.
 * @param path The filepath to the binary executable
 * @param dest The destination for the data
 * @param size The size of the destination buffer
 * @throws Throws a `std::runtime_error` if unable to open file
 */
void ReadInBinaryFile(const std::string& path, byte* dest, std::size_t size);

/**
 * Stores the binary executable from src to a file at `path`.
 * Writes `src_size` bytes from src and pads the rest of the file
 * until `img_size` with `0x00`;
 * @param path The filepath to the binary executable
 * @param src The source for the data
 * @param src_size The size of the source buffer
 * @param img_size The size the final file should be
 * @throws Throws a `std::runtime_error` if unable to open file
 */
void WriteOutBinaryFile(const std::string& path, byte* src, std::size_t src_size, std::size_t img_size);