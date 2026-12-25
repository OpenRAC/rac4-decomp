#include "common.h"
#include "names/levels.h"

// Store the big-endian word at bytes into *out.

/* Reads a big-endian 32-bit word from four bytes and stores it. */
void dnas_read_be32(u32 *out, u8 *bytes) {
    *out = ((bytes[0] << 24) | bytes[3]) | ((bytes[2] << 8) | (bytes[1] << 16));
}
