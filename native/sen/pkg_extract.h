#pragma once

#include <cstdint>
#include <optional>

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

// returns whether the flags indicate that the file has a checksum.
// if true, the first four bytes of the data are the checksum and should not be considered as part
// of the actual data, but note that the CompressedSize field includes these four bytes.
inline bool IsPkgFileChecksummed(uint32_t flags) {
    return (flags & 0x2) != 0;
}

// returns the expected uncompressed size of a file in a PKG.
// the three parameters should be taken directly from the PKG header fields.
inline std::optional<uint32_t>
    GetPkgFileUncompressedSize(uint32_t flags, uint32_t uncompressedSize, uint32_t compressedSize) {
    if (IsPkgFileCompressed(flags)) {
        return uncompressedSize;
    }
    if (IsPkgFileChecksummed(flags)) {
        if (compressedSize < 4) {
            // note: in the actual game code this just underflows...
            return std::nullopt;
        }
        return compressedSize - 4;
    }
    return compressedSize;
}
} // namespace SenLib
