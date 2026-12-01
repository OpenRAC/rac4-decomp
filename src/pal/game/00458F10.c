/* cflags: -fno-sched-spec -fno-strength-reduce */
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

extern u64 D_0020C220[];
extern Disp *D_0021DAFC;
extern s32 D_0021DEF4;
extern u8 D_00171E6B[];

void func_00458F10(s32 arg0, s32 arg1) {
    u64 *p;
    u64 *b;
    s32 flag;
    s32 w;
    s32 x;
    u64 lo;
    u64 hi;
    s32 i;

    b = D_0020C220;
    b[0] = 0x308B400000000001ULL;
    b[1] = 0xEEE;
    b[2] = 0x30000;
    b[3] = 0x47;
    b[4] = 0x100000261ULL;
    b[5] = 0x14;
    b[6] = ((u64)D_0021DAFC->x156 << 5) | ((u64)(((u16)D_0021DAFC->x150 >> 6) & 0x3F) << 14) |
           ((u64)D_0021DAFC->x154 << 20) | 0xEA8000000ULL;
    b[7] = 6;
    b[8] = 0x4400000000008010ULL;
    b[9] = 0x5353;
    flag = arg1;
    if (arg0 == 0) {
        flag = D_00171E6B[0] != 0;
    }
    if (flag) {
        x = D_0021DAFC->x15A;
    } else {
        x = D_0021DAFC->x15A * 0x73 / 0xA0;
    }
    w = x << 3;
    p = b + 10;
    lo = (u64)(0x7FF8 - w) << 16;
    hi = (u64)(w + 0x7FF8) << 16;
    for (i = 0; i < 16;) {
        if (D_0021DEF4 != 0) {
            s32 next = i + 1;
            *p++ = i * D_0021DAFC->x150;
            *p++ = (i * 0x280 + 0x6BF8) | lo;
            *p++ = (next * D_0021DAFC->x150) | 0x1A000000;
            *p++ = (next * 0x280 + 0x6BF8) | hi;
            i = next;
        } else {
            s32 next = i + 1;
            *p++ = i * D_0021DAFC->x150;
            *p++ = ((i << 9) + 0x6FF8) | lo;
            *p++ = (next * D_0021DAFC->x150) | 0x1A000000;
            *p++ = ((next << 9) + 0x6FF8) | hi;
            i = next;
        }
    }
}
