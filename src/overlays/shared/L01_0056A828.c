#include "common.h"

extern s32 D_00222D14;
extern s32 D_00222D60;
extern s16 *D_0028BFE0[];

typedef struct {
    s16 f0;
    u8 f2;
    u8 f3;
    s32 f4;
    u8 pad8[0x1C];
} Type1;

typedef struct {
    u8 pad0[0x50];
    Type1 entries[8];
    s32 f170;
} Type2;

// Counts entries matching arg1 in arg0's eight 0x24-byte slots and its D_0028BFE0[f170] list.
s32 func_L01_0056A828(Type2 *arg0, s32 arg1) {
    s32 count;
    s32 i;
    s16 *p;
    u8 *obj;

    if (arg0 == 0) {
        return 0;
    }
    count = 0;
    for (i = 0; i < 8; i++) {
        if (arg0->entries[i].f4 != -1) {
            if (arg1 == -1 || *(s16 *)((arg0->entries[i].f4 << 8) + D_00222D14 + 0xBC) == arg1) {
                count++;
            }
        } else {
            if (arg0->entries[i].f0 != -1 &&
                (arg1 == -1 || arg0->entries[i].f0 == arg1 || (arg0->entries[i].f0 == 0x253B && arg1 == 0x99C))) {
                count += arg0->entries[i].f2;
            }
        }
    }
    if (arg0->f170 != -1) {
        for (p = D_0028BFE0[arg0->f170];
             (arg0->f170 & 0xFF) != 0xFF && arg0->f170 <= D_00222D60 && p != 0 &&
             (p[-1] >= 0 || p == D_0028BFE0[arg0->f170]);
             p++) {
            obj = (u8 *)(D_00222D14 + ((*(u16 *)p & 0x7FFF) << 8));
            if (obj == 0) {
                break;
            }
            if (arg1 == -1 || *(s16 *)(obj + 0xBC) == arg1) {
                count++;
            }
        }
    }
    return count;
}
