#include "common.h"

typedef struct Slot {
    s16 f0;
    u8 f2;
    u8 pad3;
    s32 f4;
    u8 pad8[0x1C];
} Slot;

typedef struct Owner {
    u8 pad0[0x50];
    Slot f50[8];
    s32 f170;
} Owner;

extern u8 *D_00222E14;
extern s32 D_00222E60;
extern u16 *D_0028C0E0[];

/* Counts the slots of arg0 and the mobys of its id list D_0028C0E0[arg0->f170] whose class is arg1 (-1: any). */
s32 func_L01_0056D3E8(Owner *arg0, s32 arg1) {
    s32 i;
    u16 *ent;
    s32 count;
    u8 *r;

    if (arg0 == 0) {
        return 0;
    }
    count = 0;
    for (i = 0; i < 8; i++) {
        if (arg0->f50[i].f4 != -1) {
            if (arg1 == -1 || *(s16 *)(D_00222E14 + 0xBC + (arg0->f50[i].f4 << 8)) == arg1) {
                count++;
            }
        } else if (arg0->f50[i].f0 != -1) {
            if (arg1 == -1 || arg0->f50[i].f0 == arg1 || (arg0->f50[i].f0 == 0x253B && arg1 == 0x99C)) {
                count += arg0->f50[i].f2;
            }
        }
    }
    if (arg0->f170 != -1) {
        ent = D_0028C0E0[arg0->f170];
        while ((arg0->f170 & 0xFF) != 0xFF && arg0->f170 <= D_00222E60 && ent != 0
               && ((s16)ent[-1] >= 0 || ent == D_0028C0E0[arg0->f170])) {
            r = D_00222E14 + ((*ent & 0x7FFF) << 8);
            if (r == 0) {
                break;
            }
            if (arg1 == -1 || *(s16 *)(r + 0xBC) == arg1) {
                count++;
            }
            ent++;
        }
    }
    return count;
}
