/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} MovieRing;

/* Returns how many 2048-byte sectors lie between the start and the address, 0 for the address after the last block. */
s32 func_L00_00682C98(MovieRing *p, s32 address) {
    s32 size = p->f8 * 16 + 16;
    if (address != ((p->f4 + size) & 0xFFFFFFF)) {
        return (u32)(address - p->f0) >> 11;
    }
    return 0;
}
