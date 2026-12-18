#include <iostream>
#include <fstream>

#include <cstddef> // for size_t
#include <cstdint> // for uint
#include <vector>
#include <string>
#include <cstring>

#include "../include/main.hpp"
#include "../include/pe_struct.hpp"

int main(int argc, char const *argv[])
{
    /*
    Check si l'utilisateur a mis un path, sinon exception
    */
    if(argc != 2){
        std::cerr << "Error -> Bad usage (./main path)" << std::endl;
        return 1;
    }
    std::string path(argv[1]); // put the arg as a path

    try{
        auto buffer = load_file(path);

        if(read<uint16_t>(buffer, 0) == 0x5a4d){
            std::cout << "[+] Magic number MZ found" << std::endl;
        }
        /* Experimentation */
        DOSHeader dos = read<DOSHeader>(buffer, 0);
        PEHeader coff = read<PEHeader>(buffer, dos.e_lfanew);

        int optHeaderPointer = dos.e_lfanew + sizeof(coff);
        auto magic = read<uint16_t>(buffer, optHeaderPointer);

        if(magic == PEFormat::PE32Plus){
            OptionalHeader64 optHeader64 = read<OptionalHeader64>(buffer, optHeaderPointer);
            std::cout << "  [*] Entrypoint: 0x" << std::hex << optHeader64.imageBase + optHeader64.addressOfEntryPoint << std::endl;
            
        } else if(magic == PEFormat::PE32){
            OptionalHeader32 optHeader32 = read<OptionalHeader32>(buffer, optHeaderPointer);
            std::cout << "  [*] Entrypoint: 0x" << std::hex << optHeader32.imageBase + optHeader32.addressOfEntryPoint << std::endl;            
        } else {
            std::cerr << "Error -> Format not supported" << std::endl;
        }
        /* Fin Experimentation */

        // uint32_t e_lfanew = read<uint32_t>(buffer, 0x3c);
        // uint32_t PE_signature = 0x00004550;

        // if(read<uint32_t>(buffer, e_lfanew) == PE_signature){
        // if(read<uint16_t>(buffer, e_lfanew + 24) == 0x020b){
        //     std::cout << "  [*] PE 64 bits (PE32+)" << std::endl;
        // } else if(read<uint16_t>(buffer, e_lfanew + 24) == 0x010b){
        //     std::cout << "  [*] PE 32 bits (PE32)" << std::endl;
        // }
        // }

        // std::cout << "  [*] " << read<uint16_t>(buffer, e_lfanew + 6) << " sections" << std::endl;
        // std::cout << "  [*] " << "Entrypoint: " << std::hex << read<uint32_t>(buffer, e_lfanew + 40) << std::endl;
    }
    catch(std::exception& e){
        std::cerr << "Error -> " << e.what() << std::endl;
        return 1;
    }

    return 0;    
}

template <typename T>
T read(std::vector<uint8_t>& buffer, std::size_t offset){
    // besoin d'exception ici pour eviter les oveflow
    T value;
    std::memcpy(&value, buffer.data() + offset, sizeof(T));
    return value;
}

std::vector<uint8_t> load_file(std::string& path){
    std::ifstream file(path, std::ios::binary);
    
    if(!file){
        throw std::runtime_error("Bad file path");
    }

    // size of the file
    file.seekg(0, std::ios::end);
    std::size_t size(file.tellg());

    // getting data and putting it in the buffer
    file.seekg(0, std::ios::beg);
    std::vector<uint8_t> buffer(size);
    file.read(reinterpret_cast<char*>(buffer.data()), static_cast<std::streamsize>(size));

    std::cout << "[+] Size of the file: " << buffer.size() << " bytes" << std::endl;

    return buffer;
}