#include "common.h"

typedef struct {
    u8 pad0[9];
    u8 f9;
    u8 padA[2];
    s32 fC;
    s32 f10;
    s32 f14;
    u8 pad18[8];
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Type2;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
} Type3;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Type4;

typedef struct {
    s32 f0;
} Type5;

extern s32 func_0047D4E8(void);
extern s32 func_004E1C00(s32, s32, void *, s32, s32);
extern Type5 D_0021DDB8;
extern Type1 D_003D8500[];
extern Type2 D_003D86A0[];
extern Type3 *D_242C00[];
extern u8 D_245DDB[];

// Adds or replaces an active entry in D_003D86A0 and triggers sound if configured.
void func_0047CE78(s32 arg0, s32 arg1, s32 arg2) {
    Type4 *state;
    Type2 *best;
    s32 i;
    s32 dur;
    s32 snd;

    state = (Type4 *)func_0047D4E8();
    if (state->f1 != 0) {
        return;
    }
    if (state->f0 == 0) {
        return;
    }
    if (state->f3 == 0) {
        return;
    }

    best = NULL;
    for (i = 0; i < 8; i++) {
        dur = D_003D8500[D_003D86A0[i].f0].fC;
        if ((D_003D86A0[i].f10 == 0 && dur > 0 && D_0021DDB8.f0 - D_003D86A0[i].fC >= dur) ||
            D_003D86A0[i].fC > D_0021DDB8.f0) {
            D_003D86A0[i].f4 = 0;
            D_003D86A0[i].f0 = 0;
            D_003D86A0[i].f8 = -1;
            D_003D86A0[i].f10 = 0;
            D_003D86A0[i].fC = 0;
            D_003D86A0[i].f14 = -1;
        }

        if (D_003D86A0[i].f0 == 0) {
            best = &D_003D86A0[i];
        } else {
            if (D_003D86A0[i].f0 == arg1 && D_003D8500[arg1].f9 != 0) {
                return;
            }
            if (best == NULL) {
                best = &D_003D86A0[i];
            } else if (best->f0 != 0 && D_003D86A0[i].fC < best->fC) {
                best = &D_003D86A0[i];
            }
        }
    }

    best->f0 = arg1;
    best->f8 = arg2;
    best->f4 = 0;
    best->fC = D_0021DDB8.f0;
    best->f14 = -1;
    snd = D_003D8500[arg1].f10;
    if (snd >= 0) {
        func_004E1C00(D_242C00[D_245DDB[0]]->f28 + (snd << 5), 0, NULL, 0, 0x400);
    }
}
