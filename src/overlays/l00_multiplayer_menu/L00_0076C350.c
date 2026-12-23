/* cflags: -mno-split-addresses */
#include "common.h"

extern u8 *D_002233A4[];

typedef struct {
    u8 b[0x168];
} Block;

// Clears a byte in the record at +0x3C of the global and copies a 0x168-byte block into it.
void func_L00_0076C350(Block *src) {
    u8 *base = *(u8 **)(D_002233A4[0] + 0x3C);

    base[0x23C] = 0;
    *(Block *)(base + 0x240) = *src;
}
