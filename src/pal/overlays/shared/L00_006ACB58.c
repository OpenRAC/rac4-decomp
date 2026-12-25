#include "common.h"
#include "names/pal/resident_data.h"

typedef struct Cfg {
    u8 pad0[0x160A];
    s16 x160A;
    s16 x160C;
    s16 x160E;
    s16 pad1610;
    s16 x1612[9];
    s16 x1624;
    s16 x1626;
    s16 x1628;
    s16 x162A;
    s16 x162C[0xC];
    s16 x1644[8];
} Cfg;

typedef struct Opts {
    s8 x0;
    s8 x1;
    s8 x2;
    s8 x3;
    u8 pad4[0x38];
    s32 x3C;
} Opts;

extern Cfg D_001721E0;
extern u8 *D_L00_0021E070;
extern Opts *match_rules;
extern s32 current_level;
extern s32 *hero_count_ptr;
s32 match_setup = 0;

void func_L00_006ACB58(void) {
    u8 *p = D_L00_0021E070;
    s32 a;
    s32 b;
    s32 t;
    s32 flag;
    s32 i;
    Opts *o;
    s32 g;

    a = p[0x1A8];
    t = a * D_001721E0.x160C;
    b = p[0x1A9];
    t += D_001721E0.x1644[b];
    if (b == 0) {
        t += a * D_001721E0.x160E;
    }
    o = match_rules;
    g = current_level;
    flag = o->x3C & 1;
    for (i = 0; i < 9; i++) {
        if (flag) {
            t += D_001721E0.x1612[i];
        }
    }
    if (o->x2) {
        t += D_001721E0.x1624;
    }
    if (o->x0) {
        t += D_001721E0.x1626;
    }
    if (o->x1) {
        t += D_001721E0.x1628;
    }
    if (o->x3) {
        t += D_001721E0.x162A;
    }
    if ((u32)(g - 0x29) < 0x13) {
        t += D_001721E0.x162C[g - 0x28];
    }
    if (D_001721E0.x160A < t || *hero_count_ptr >= 2) {
        match_setup = 30;
    } else {
        match_setup = 60;
    }
}
