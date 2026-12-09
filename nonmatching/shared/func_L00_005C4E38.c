/* cflags: -mno-split-addresses */
/*
 * SIZE ours 668 / disc 700. Packet setup orders global-pointer loads, stores, and the header calculations differently.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_005C4E38 nonmatching/shared/func_L00_005C4E38.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x160];
    s16 width, height, f164, f166, f168, f16A;
    u16 f16C;
    s16 f16E;
} Type1;

extern Type1 D_00206A40;
extern u32 *D_00222EE0;
s64 D_0021DA58 = 0;
extern void func_00453630(void *, s32);
extern void func_00138AA0(s64 *, s32, s32, s32, s32, s32);

/* Set up size-dependent graphics state and emit its command packets. */
void func_L00_005C4E38(s32 x, s32 y, s32 address, s32 alternate, u32 value) {
    Type1 *state = &D_00206A40;
    s32 shift = x - 6;
    s32 extent;
    s64 *packet;
    s64 *setup;
    s64 flags;
    if (shift <= 0) shift = 1;
    D_0021DA58 = (address >> 8) | ((s64)(1 << shift) << 14)
               | ((s64)x << 26) | ((s64)y << 30) | 0x400000000UL;
    state->f166 = address >> 13;
    state->width = 1 << x;
    state->height = 1 << y;
    func_00453630(D_00222EE0, 0xF0);
    D_00222EE0[0] = 0x1000000E;
    D_00222EE0[1] = 0;
    D_00222EE0[2] = 0;
    D_00222EE0[3] = 0x5000000E;
    D_00222EE0 += 4;
    setup = (s64 *)D_00222EE0;
    setup[0] = 0x1000000000000008UL;
    setup[1] = 0xE;
    D_00222EE0 = (u32 *)(setup + 2);
    func_00138AA0(setup + 2, state->f164, state->width, state->height, 3, 0);
    setup[2] = (setup[2] & ~0x1FFL) | (state->f166 & 0x1FF);
    flags = (s64)(state->f16C & 0xF) << 24;
    if (alternate) {
        extent = x + y;
        if (extent > 16) extent = 16;
        flags |= (address - (4 << extent)) >> 13;
    } else {
        flags |= state->f16E;
    }
    setup[4] = flags;
    D_00222EE0 += 32;
    packet = (s64 *)D_00222EE0;
    packet[0] = 0x1000000000000001UL;
    packet[1] = 0xE;
    packet[2] = 0x30003;
    packet[3] = 0x47;
    packet[4] = 0x4400000000008001UL;
    packet[5] = 0x4410;
    packet[6] = 0x106;
    packet[7] = value;
    packet[8] = (0x8000 - state->width * 8) | ((s64)(0x8000 - state->height * 8) << 16);
    packet[9] = (0x8000 + state->width * 8) | ((s64)(0x7FF0 + state->height * 8) << 16);
    D_00222EE0 += 20;
}

