#include "common.h"

typedef int Quad __attribute__((mode(TI)));

extern u8 *D_00221F20;
extern Quad D_0021FFD0;

/* Appends a packet header, a template quadword and two data quadwords. */
void func_00438320(void)
{
    u64 *packet;

    ((u32 *)D_00221F20)[0] = 0x10000003;
    ((u32 *)D_00221F20)[1] = 0;
    ((u32 *)D_00221F20)[2] = 0;
    ((u32 *)D_00221F20)[3] = 0x50000003;
    D_00221F20 += 16;
    *(Quad *)D_00221F20 = D_0021FFD0;
    D_00221F20 += 16;
    packet = (u64 *)D_00221F20;
    packet[0] = 0x101;
    packet[1] = 0x80000000ULL;
    packet[2] = 0x8FE86FF8ULL;
    packet[3] = 0x8FE88FF8ULL;
    D_00221F20 += 32;
}
