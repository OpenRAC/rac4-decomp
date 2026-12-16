/* cflags: @divpad -fno-opt-stack */
#include "common.h"

typedef struct {
    void *unk0;
    s32 pad4[2];
    f32 *unkC;
    s32 pad10;
    f32 *unk14;
    f32 *unk18;
    f32 *unk1C;
    f32 *unk20;
    s32 pad24[9];
    f32 unk48;
    f32 unk4C;
    s32 pad50[3];
    s16 unk5C;
    s16 pad5E;
    s32 pad60[2];
    s32 unk68;
} Type1;

extern void func_0014FF60(void *arg0, void *arg1, f32 *arg2, f32 *arg3, f32 *arg4,
                   f32 *arg5, f32 *arg6, s32 *arg7, f32 arg8, f32 arg9,
                   f32 arg10, f32 *arg11, s32 *arg12);

void func_0014FE60(Type1 *o, f32 *sel, void *arg2, s32 *pos, f32 *arg4, s32 *arg5)
{
    f32 limit = o->unk48 * 160.0f;
    f32 ratio = o->unk4C;

    if (ratio <= limit) {
        f32 *p;

        ratio /= limit;
        p = sel + 2;
        if (ratio < 0.75f) {
            p = sel;
        }
        func_0014FF60(o->unk0, arg2, o->unkC, o->unk14, o->unk18, o->unk1C,
                      o->unk20, &o->unk68, p[0], p[1], ratio, arg4, arg5);
        *pos += 0x50;
        o->unk4C += 80.0f;
    }
    if (o->unk5C == 0 && o->unk4C > limit) {
        o->unk4C -= limit;
    }
}
