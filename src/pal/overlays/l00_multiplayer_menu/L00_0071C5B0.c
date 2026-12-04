#include "common.h"

typedef struct Pl {
    u8 pad0[0x1C0];
    s32 x1C0;
    s32 x1C4;
    u8 pad1C8[0x5C0 - 0x1C8];
} Pl;

typedef struct Obj {
    u8 pad0[0x108];
    s32 x108;
} Obj;

extern Pl D_001EE680[];
extern s32 D_004D7940[];
extern s32 D_004D7960[];
extern s32 D_004D7980[];
extern s32 D_004D79A0[];

s32 func_L00_0071C5B0(Obj *obj, Pl *pl) {
    s32 i = pl - D_001EE680;
    s32 r = 0;
    s32 *b;
    s32 *c;

    if (obj->x108 != 0) {
        if (pl->x1C4 & 0x40) {
            r = 7;
        } else if (pl->x1C4 & 0x10) {
            r = 5;
        } else if (pl->x1C0 & 0x1000) {
            r = 1;
        } else if (pl->x1C0 & 0x4000) {
            r = 2;
        } else if (pl->x1C0 & 0x8000) {
            r = 3;
        } else if (pl->x1C0 & 0x2000) {
            r = 4;
        } else if (pl->x1C4 & 0x80) {
            r = 8;
        } else if (pl->x1C4 & 0x20) {
            r = 6;
        } else if (pl->x1C4 & 0x100) {
            r = 9;
        } else if (pl->x1C4 & 0x800) {
            r = 10;
        } else if (pl->x1C4 & 0x4) {
            r = 11;
        } else if (pl->x1C4 & 0x1) {
            r = 12;
        } else if (pl->x1C4 & 0x200) {
            r = 13;
        } else if (pl->x1C4 & 0x8) {
            r = 14;
        } else if (pl->x1C4 & 0x2) {
            r = 15;
        } else if (pl->x1C4 & 0x400) {
            r = 16;
        } else {
            r = 0;
        }
        if (r == D_004D7940[i]) {
            b = &D_004D7960[i];
            if (*b <= 0 || --*b <= 0) {
                c = &D_004D7980[i];
                if (*c < 6) {
                    *c += 1;
                }
                *b = D_004D79A0[*c];
            } else {
                r = 0;
            }
        } else {
            D_004D7980[i] = 0;
            D_004D7960[i] = D_004D79A0[0];
            D_004D7940[i] = r;
        }
    }
    return r;
}
