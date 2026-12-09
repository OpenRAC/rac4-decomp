#include "common.h"

typedef struct {
    u8 pad0[0x3D];
    u8 v3D;
    u8 pad1[6];
    f32 v44;
    u8 v48[4];
    s32 v4C;
} St_4ADDE0;

extern St_4ADDE0 D_3091A0[];
extern u8 D_0021F710[];

void func_004ADDE0(s32 arg0, s32 arg1)
{
    St_4ADDE0 *p = &D_3091A0[arg0];

    if (arg1 != p->v4C) {
        p->v4C = arg1;
        p->v3D = arg1 >= 2 ? 1 : 0;
        if (p->v3D) {
            func_0011D920((s8 *)p->v48, (s8 *)D_0021F710, arg1);
            p->v44 = 1.0f;
        }
    }
}
