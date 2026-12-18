#include <iostream>
#include <fstream>

#include <cstddef> // for size_t
#include <cstdint> // for uint
#include <vector>

#include <string>
#include <cstring>
#include <sstream>

#include <typeinfo> // for debug types

#include "../include/main.hpp"
#include "../include/pe_struct.hpp"

int main(int argc, char const *argv[])
{
    /*
    Check si l'utilisateur a mis un path, sinon exception
    */
    if(argc != 2){
        std::cerr << "Bad usage (./main path)" << std::endl;
        return 1;
    }
    std::string path(argv[1]); // put the arg as a path

    try{
        auto buffer = load_file(path);

        if(!(read<uint16_t>(buffer, 0) == 0x5a4d)){
            throw std::invalid_argument("This file is not a PE file");
        }

        /* Experimentation */
        DOSHeader dos = read<DOSHeader>(buffer, 0);
        PEHeader coff = read<PEHeader>(buffer, dos.e_lfanew);

        int optHeaderPointer = dos.e_lfanew + sizeof(coff);
        auto magic = read<uint16_t>(buffer, optHeaderPointer);

        if(magic == PEFormat::PE32Plus){
            OptionalHeader64 optHeader64 = read<OptionalHeader64>(buffer, optHeaderPointer);

            // PEFormat
            std::string PEformat = "PE32+ executable";

            // Get the Architecture Type
            std::string arch = get_arch(coff);

            // Get the Subsystem Type
            std::string subsystem = get_subsystem(static_cast<int>(optHeader64.subsystem));

            // Compute entrypoint
            std::ostringstream stream;
            stream << std::hex << optHeader64.imageBase + optHeader64.addressOfEntryPoint;
            std::string entrypoint = stream.str();

            // Print the parse infos
            print_parsePE(path, PEformat, subsystem, coff, entrypoint);
        } else if(magic == PEFormat::PE32){
            OptionalHeader32 optHeader32 = read<OptionalHeader32>(buffer, optHeaderPointer);

            // PEFormat
            std::string PEformat = "PE32 executable";

            // Get the Architecture Type
            std::string arch = get_arch(coff);

            // Get the Subsystem Type
            std::string subsystem = get_subsystem(static_cast<int>(optHeader32.subsystem));

            // Compute entrypoint
            std::ostringstream stream;
            stream << std::hex << optHeader32.imageBase + optHeader32.addressOfEntryPoint;
            std::string entrypoint = stream.str();

            // Print the parse infos
            print_parsePE(path, PEformat, subsystem, coff, entrypoint);            
        
        } else if(magic == PEFormat::ROM) {
            throw std::invalid_argument("PE ROM image are not accepted");
        } else {
            // add the magic value in hex for information
            std::ostringstream stream;
            stream << "PE Unknown PE signature 0x" << std::hex << magic;
            std::string error_str = stream.str();
            throw std::invalid_argument(error_str);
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

    // std::cout << "[+] Size of the file: " << buffer.size() << " bytes" << std::endl;

    return buffer;
}

std::string get_arch(const PEHeader& coff){
    std::string arch;
    switch(static_cast<int>(coff.architecture))
    {
        case ArchitectureType::I386: 
            arch = "Intel 80386";
            break;
        case ArchitectureType::AMD64: 
            arch = "x86-64";
            break;
        case ArchitectureType::ARM: 
            arch = "ARM little endian";
            break;
        case ArchitectureType::ARMNT: 
            arch = "ARM Thumb-2";
            break;
        case ArchitectureType::ARM64: 
            arch = "ARM64";
            break;
        case ArchitectureType::IA64: 
            arch = "Intel Itanium";
            break;
        case ArchitectureType::EBC: 
            arch = "EFI Byte Code";
            break;
        case ArchitectureType::RISCV32: 
            arch = "RISC-V 32-bit";
            break;
        case ArchitectureType::RISCV64: 
            arch = "RISC-V 64-bit";
            break;
        case ArchitectureType::LOONGARCH64: 
            arch = "LoongArch 64-bit";
            break;
        case ArchitectureType::POWERPC: 
            arch = "PowerPC";
            break;
        case ArchitectureType::MIPSFPU: 
            arch = "MIPS with FPU";
            break;
        default:
            arch = "arch not found";
            break;
    }
    return arch;
}

std::string get_subsystem(int value){
    std::string subsystem;
    switch(value){
        case SubsystemType::WindowsCUI:
            subsystem = "console";
            break;
        default:
            subsystem = "subsystem not found";
            break;
    }
    return subsystem;
}

void print_parsePE(std::string path, std::string PEformat, std::string subsystem, const PEHeader& coff, std::string entrypoint){
    std::cout << path << ": " << PEformat << " (" << subsystem << ") " << get_arch(coff) << ", for MS Windows, " << coff.numberOfSections << " sections," << " entrypoint: 0x" << entrypoint << std::endl;
}