#include "common.h"

extern u8 D_1EE600[][0x5C0];
extern s32 D_004C33F0[];
extern u8 D_171DEC[];
extern f32 D_00222190;
extern s32 D_0021E6B4;

s32 func_L00_00599CA8(void *, void *);

void func_L00_0059A0B0(void) {
    struct { s32 a; u8 b; u8 pad[11]; } tmp;
    s32 v;
    s32 i;
    u8 *ent;
    f32 val;

    for (i = 0; i < 8; i++) {
        ent = D_1EE600[i];
        if (ent[0x559] != 0) {
            func_L00_00599CA8(&tmp, ent);
            if (D_171DEC[i] != 0 && (D_0021E6B4 == 1 || (&D_00222190)[i] < 1.0f)) {
                v = D_004C33F0[i] + tmp.a;
                D_004C33F0[i] = v;
                if (v >= 0x100) {
                    ent[0x188] = 1;
                    D_004C33F0[i] = v - 0xFF;
                } else {
                    ent[0x188] = 0;
                }
                ent[0x189] = tmp.b;
            }
        } else {
            ent[0x188] = 0;
            ent[0x189] = 0;
        }
    }
}
