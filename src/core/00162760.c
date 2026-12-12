#include "common.h"

typedef struct {
    u8 pad0[0xFA];
    u8 unkFA[0xA];
    u8 unk104[0xA];
} T;

typedef struct {
    u8 pad0[0x8];
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 pad14[0x2C - 0x14];
    s32 unk2C;
} S;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
} U;

extern S D_00172160;
extern T *D_0021DFE8;
extern U D_2120D0;
extern s32 func_01E9E918(s32 arg0, s32 arg1);

void func_00162760(s32 arg0) {
    s32 v;
    s32 i;

    v = D_00172160.unk8;
    if (v == 0) {
        v = D_00172160.unkC;
        if (v == 0) {
            return;
        }
    }
    if (D_0021DFE8 == 0) {
        return;
    }
    for (i = 0; i < 0xA; i++) {
        if (D_0021DFE8->unk104[i] == D_00172160.unk10) {
            D_00172160.unk2C = D_0021DFE8->unkFA[i];
            break;
        }
    }
    if (arg0 != 0) {
        if (D_2120D0.unk14 != 0) {
            D_2120D0.unk14 = 0;
            func_01E9E918(v, 0);
        }
    } else {
        if (D_2120D0.unk14 == 0) {
            D_2120D0.unk14 = D_00172160.unk2C + 1;
            func_01E9E918(v, D_2120D0.unk14);
        }
    }
}
