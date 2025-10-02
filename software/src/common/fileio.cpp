#include <fstream>
#include "fileio.hpp"

void ReadInBinaryFile(const std::string& path, byte* dest, std::size_t size)
{
    std::ifstream program_file(path, std::ios::binary);

    if(!program_file)
        throw std::runtime_error("Unable to open binary file: " + path);
    
    program_file.read(reinterpret_cast<char*>(dest), size);
    program_file.close();
}

void WriteOutBinaryFile(const std::string& path, byte* src, std::size_t src_size, std::size_t img_size)
{
    // Check that image size is greater or equal to the source size
    if(src_size > img_size)
        throw std::runtime_error("Data source is larger than image size.");

    // Open file in binary write mode
    std::ofstream program_file(path, std::ios::binary);

    // Verify that the file is open for writing
    if(!program_file)
        throw std::runtime_error("Unable to open file '" + path + "' for writing.");

    // Write data to the file
    program_file.write(reinterpret_cast<char*>(src), src_size);

    // Pad the file if needed
    if(src_size != img_size)
    {
        while(src_size < img_size)
        {
            program_file.put('\0');
            src_size++;
        }
    }

    program_file.close();
}