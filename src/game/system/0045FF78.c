#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} SifDmaRequest;

extern void func_00126F60(SifDmaRequest *, s32);

/* Sends a block to the IOP by SIF DMA in pieces of at most 0xFFFF0 bytes. */
void func_0045FF78(s32 source, s32 dest, s32 size)
{
    s32 remaining = size;
    s32 offset = 0;
    s32 maximum = 0xFFFF0;
    s32 chunk;
    SifDmaRequest params;
    do {
        chunk = maximum < remaining ? maximum : remaining;
        params.f0 = source + offset;
        params.f4 = dest + offset;
        params.f8 = chunk;
        params.fC = 0;
        func_00126F60(&params, 1);
        remaining -= chunk;
        offset += chunk;
    } while (remaining != 0);
}
