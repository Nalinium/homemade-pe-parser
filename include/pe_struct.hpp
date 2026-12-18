#ifndef PE_STRUCT_INCLUDED
#define PE_STRUCT_INCLUDED

#include <cstdint>

/*
Enumeration
*/

namespace PEFormat{
    enum PEFormat : uint16_t {
        ROM = 0x107, // 07 01
        PE32 = 0x10B, // 0B 01
        PE32Plus = 0x20B // 0B 02
    };
}

namespace ArchitectureType{
    enum ArchitectureType : uint16_t {
        Unknown = 0x00,
        ALPHAAXPOld = 0x183,
        ALPHAAXP = 0x184,
        ALPHAAXP64Bit = 0x284,
        AM33 = 0x1D3,
        AMD64 = 0x8664,
        ARM = 0x1C0,
        ARM64 = 0xAA64,
        ARMNT = 0x1C4,
        CLRPureMSIL = 0xC0EE,
        EBC = 0xEBC,
        I386 = 0x14C,
        I860 = 0x14D,
        IA64 = 0x200,
        LOONGARCH32 = 0x6232,
        LOONGARCH64 = 0x6264,
        M32R = 0x9041,
        MIPS16 = 0x266,
        MIPSFPU = 0x366,
        MIPSFPU16 = 0x466,
        MOTOROLA68000 = 0x268,
        POWERPC = 0x1F0,
        POWERPCFP = 0x1F1,
        POWERPC64 = 0x1F2,
        R3000 = 0x162,
        R4000 = 0x166,
        R10000 = 0x168,
        RISCV32 = 0x5032,
        RISCV64 = 0x5064,
        RISCV128 = 0x5128,
        SH3 = 0x1A2,
        SH3DSP = 0x1A3,
        SH4 = 0x1A6,
        SH5 = 0x1A8,
        THUMB = 0x1C2,
        WCEMIPSV2 = 0x169
    };
}

namespace SubsystemType{
    enum SubsystemType : uint16_t {
        Unknown = 0x00,
        Native = 0x01,
        WindowsGUI = 0x02,
        WindowsCUI = 0x03,
        OS2CUI = 0x05,
        POSIXCUI = 0x07,
        Windows9xNative = 0x08,
        WindowsCEGUI = 0x09,
        EFIApplication = 0x0A,
        EFIBootServiceDriver = 0x0B,
        EFIRuntimeDriver = 0x0C,
        EFIROM = 0x0D,
        Xbox = 0x0E,
        WindowsBootApplication = 0x10
    };
}

/*
Structure
*/

struct DOSHeader
{
    char e_magic[2]; // MZ signature
    uint16_t extraPageSize;
    uint16_t numberOfPages;
    uint16_t relocations;
    uint16_t headerSizeInParagraphs;
    uint16_t minimumAllocatedParagraphs;
    uint16_t maximumAllocatedParagraphs;
    uint16_t initialSSValue;
    uint16_t initialRelativeSPValue;
    uint16_t checksum;
    uint16_t initialRelativeIPValue;
    uint16_t initialCSValue;
    uint16_t relocationsTablePointer;
    uint16_t overlayNumber;
    uint16_t reservedWords[4];
    uint16_t oemIdentifier;
    uint16_t oemInformation;
    uint16_t otherReservedWords[10];
    uint32_t e_lfanew; // coffHeaderPointer
};
static_assert(sizeof(DOSHeader) == 64);

struct PEHeader {
    char signature[4];
    ArchitectureType::ArchitectureType architecture;
    uint16_t numberOfSections;
    uint32_t timeDateStamp;
    uint32_t pointerToSymbolTable;
    uint32_t numberOfSymbols;
    uint16_t sizeOfOptionalHeader;
    uint16_t characteristics;
};
static_assert(sizeof(PEHeader) == 24);

// Define two types of Optional Header, for PE32 and PE32+
struct DataDirectory {
    uint32_t rva;
    uint32_t size;
};
static_assert(sizeof(DataDirectory) == 8);

struct OptionalHeader32 {
    PEFormat::PEFormat magic;
    uint8_t majorLinkerVersion;
    uint8_t minorLinkerVersion;
    uint32_t sizeOfCode;
    uint32_t sizeOfInitializedData;
    uint32_t sizeOfUninitializedData;
    uint32_t addressOfEntryPoint;
    uint32_t baseOfCode;

    // This 8 bytes depends on the 32bits arch
    uint32_t baseOfData;
    uint32_t imageBase;

    uint32_t virtualSectionAlignment;
    uint32_t rawSectionAlignment;
    uint16_t majorOperatingSystemVersion;
    uint16_t minorOperatingSystemVersion;
    uint16_t majorImageVersion;
    uint16_t minorImageVersion;
    uint16_t majorSubsystemVersion;
    uint16_t minorSubsystemVersion;
    uint32_t win32VersionValue;
    uint32_t sizeOfImage;
    uint32_t sizeOfHeaders;
    uint32_t checksum;
    SubsystemType::SubsystemType subsystem;
    uint16_t dllCharacteristics;

    // Depends on the 32bits arch
    uint32_t sizeOfStackReserve;
    uint32_t sizeOfStackCommit;
    uint32_t sizeOfHeapReserve;
    uint32_t sizeOfHeapCommit;

    uint32_t loaderFlags;
    uint32_t numberOfRVAsAndSizes;
    DataDirectory directories;
};
static_assert(sizeof(OptionalHeader32) == 104);

struct OptionalHeader64 {
    PEFormat::PEFormat magic;
    uint8_t majorLinkerVersion;
    uint8_t minorLinkerVersion;
    uint32_t sizeOfCode;
    uint32_t sizeOfInitializedData;
    uint32_t sizeOfUninitializedData;
    uint32_t addressOfEntryPoint;
    uint32_t baseOfCode;

    // This 8 bytes depends on the 32bits arch
    uint64_t imageBase;

    uint32_t virtualSectionAlignment;
    uint32_t rawSectionAlignment;
    uint16_t majorOperatingSystemVersion;
    uint16_t minorOperatingSystemVersion;
    uint16_t majorImageVersion;
    uint16_t minorImageVersion;
    uint16_t majorSubsystemVersion;
    uint16_t minorSubsystemVersion;
    uint32_t win32VersionValue;
    uint32_t sizeOfImage;
    uint32_t sizeOfHeaders;
    uint32_t checksum;
    SubsystemType::SubsystemType subsystem;
    uint16_t dllCharacteristics;

    // Depends on the 32bits arch
    uint64_t sizeOfStackReserve;
    uint64_t sizeOfStackCommit;
    uint64_t sizeOfHeapReserve;
    uint64_t sizeOfHeapCommit;

    uint32_t loaderFlags;
    uint32_t numberOfRVAsAndSizes;
    DataDirectory directories;
};
static_assert(sizeof(OptionalHeader64) == 120);

// #pragma pack(push, 1) // Delete padding
// #pragma pack(pop)

#endif /* PE_STRUCT_INCLUDED */
