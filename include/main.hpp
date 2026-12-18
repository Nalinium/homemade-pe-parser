#ifndef MAIN_INCLUDED
#define MAIN_INCLUDED
#include <cstddef> // for size_t
#include <cstdint> // for uint
#include <vector>
#include <string>

/*
Template for reading the binary at different offset in the file and return any types
Safe guard for buffer overflow
Need the buffer (vector of uint8_t), and the offset (size_t)
*/
template <typename T>
T read(std::vector<uint8_t>& buffer, std::size_t offset);

/*
Function for loading a file and writing the data in a buffer (vector with 1 bytes (uint8_t) per line)
*/
std::vector<uint8_t> load_file(std::string& path);

#endif /* MAIN_INCLUDED */
