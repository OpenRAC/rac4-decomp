#include "common.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 v;
    u8 b;
} S_Out;

typedef struct {
    u8 pad0[0x188];
    u8 f188;
    u8 f189;
    u8 pad18A[0x559 - 0x18A];
    u8 f559;
    u8 pad55A[0x5C0 - 0x55A];
} S_Ent;

extern S_Ent main_pad[];
extern s32 D_004C3530[];
extern u8 D_00171E6C[];
s32 D_0021E734 = 0;
extern f32 D_00222290;

extern s32 func_004395A8(S_Out *, S_Ent *);

void func_L00_0059ACB0(void)
{
    S_Out out;
    s32 i;

    for (i = 0; i < 8; i++) {
        S_Ent *e = &main_pad[i];
        if (e->f559 != 0) {
            func_004395A8(&out, e);
            if (D_00171E6C[i] != 0 && (D_0021E734 == 1 || D_00222290 < 1.0f)) {
                s32 v;
                v = D_004C3530[i] += out.v;
                if (v >= 0x100) {
                    e->f188 = 1;
                    D_004C3530[i] = v - 0xFF;
                } else {
                    e->f188 = 0;
                }
                e->f189 = out.b;
            }
        } else {
            e->f188 = 0;
            e->f189 = 0;
        }
    }
}
