/* cflags: -fno-sched-spec -fno-strength-reduce */
/* C from the PAL source src/pal/game/00458F10.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct {
    u8 pad0[0x150];
    s16 x150;
    u8 pad152[0x154 - 0x152];
    s16 x154;
    s16 x156;
    u8 pad158[0x15A - 0x158];
    s16 x15A;
} Disp;

extern u64 D_0020C1A0[];
extern Disp *D_0021DA7C;
extern s32 D_0021DE6C;
extern u8 D_00171DEB[];

void func_004586F8(s32 arg0, s32 arg1) {
    u64 *p;
    u64 *b;
    s32 flag;
    s32 w;
    s32 x;
    u64 lo;
    u64 hi;
    s32 i;

    b = D_0020C1A0;
    b[0] = 0x308B400000000001ULL;
    b[1] = 0xEEE;
    b[2] = 0x30000;
    b[3] = 0x47;
    b[4] = 0x100000261ULL;
    b[5] = 0x14;
    b[6] = ((u64)D_0021DA7C->x156 << 5) | ((u64)(((u16)D_0021DA7C->x150 >> 6) & 0x3F) << 14) |
           ((u64)D_0021DA7C->x154 << 20) | 0xEA8000000ULL;
    b[7] = 6;
    b[8] = 0x4400000000008010ULL;
    b[9] = 0x5353;
    flag = arg1;
    if (arg0 == 0) {
        flag = D_00171DEB[0] != 0;
    }
    if (flag) {
        x = D_0021DA7C->x15A;
    } else {
        x = D_0021DA7C->x15A * 0x73 / 0xA0;
    }
    w = x << 3;
    p = b + 10;
    lo = (u64)(0x7FF8 - w) << 16;
    hi = (u64)(w + 0x7FF8) << 16;
    for (i = 0; i < 16;) {
        if (D_0021DE6C != 0) {
            s32 next = i + 1;
            *p++ = i * D_0021DA7C->x150;
            *p++ = (i * 0x280 + 0x6BF8) | lo;
            *p++ = (next * D_0021DA7C->x150) | 0x1A000000;
            *p++ = (next * 0x280 + 0x6BF8) | hi;
            i = next;
        } else {
            s32 next = i + 1;
            *p++ = i * D_0021DA7C->x150;
            *p++ = ((i << 9) + 0x6FF8) | lo;
            *p++ = (next * D_0021DA7C->x150) | 0x1A000000;
            *p++ = ((next << 9) + 0x6FF8) | hi;
            i = next;
        }
    }
}
