/* cflags: @ee296 -Os -G0 -fno-strict-aliasing -falign-jumps=8 */
#include "common.h"

extern s32 func_01EBB0E0(s32, s32, s32, s32);

typedef struct Pkt { u8 b0; u8 b1; u8 b2; u8 b3; s8 c; s8 d; } Pkt;

/* Look up two entries (0x50 bytes each) named by a packet and notify the first set one. */
s32 func_01EBA2B0(u8 *a0, s32 a1, Pkt *a2) {
    Pkt p;
    s32 tab;
    u8 *e1;
    u8 *e2;
    u32 i1;
    u32 i2;

    if (*(u16 *)(a0 + 0x1A4) != *(u16 *)(a0 + 0x1A2)) {
        return 0;
    }
    p = *a2;
    tab = *(s32 *)(a0 + 0x184);
    i1 = *(u16 *)(&p.b2);
    e1 = (u8 *)((((i1 << 2) + i1) << 4) + tab);
    if (*(s32 *)(e1 + 4) == 0 && *(s32 *)(e1 + 8) == 0) {
        return 0;
    }
    i2 = *(u16 *)(&p.c);
    e2 = (u8 *)((((i2 << 2) + i2) << 4) + tab);
    if (*(s32 *)(e2 + 4) != 0) {
        func_01EBB0E0((s32)a0, *(s32 *)(e2 + 4), 1, 0xD2F3);
        return 0;
    }
    if (*(s32 *)(e2 + 8) != 0) {
        func_01EBB0E0((s32)a0, *(s32 *)(e2 + 8), 1, 0xD2F3);
    }
    return 0;
}
