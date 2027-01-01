#pragma once

#include <cstdint>

#include "util/endian.h"

namespace SenLib {
bool ExtractAndDecompressPkgFile(char* uncompressedDataBuffer,
                                 uint32_t uncompressedDataLength,
                                 const char* compressedDataBuffer,
                                 uint32_t compressedDataLength,
                                 uint32_t flags,
                                 HyoutaUtils::EndianUtils::Endianness e);

// returns whether the flags indicate that the file is compressed.
// if true, the CompressedSize field and the UncompressedSize field contain the values as suggested
// by their names. if false, the UncompressedSize field is completely ignored, and the filesize is
// just the value in the CompressedSize field.
inline bool IsPkgFileCompressed(uint32_t flags) {
    return (flags & 0x1d) != 0;
}
} // namespace SenLib
