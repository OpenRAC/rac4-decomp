/* cflags:  */
#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} ColorPair;

typedef struct {
    f32 t;
    s32 from;
    s32 to;
    u8 padC[0x34 - 0xC];
    u8 target[1];
} Blend;

typedef struct {
    u8 pad0[0xAC];
    Blend *blend;
} Owner;

extern ColorPair D_003980C8[];
extern s32 func_00453C68(s32, s32, f32);
extern void func_L01_005A0228(Owner *, void *, s32, s32, f32);

void func_L41_00440B38(Owner *owner)
{
    Blend *b = owner->blend;
    f32 t = b->t;
    s32 c0;
    s32 c1;

    if (b->from != 10) {
        t = (t + 1.0f) * 0.5f;
        if (b->to < b->from) {
            t = 1.0f - t;
        }
    } else if (t < 0.0f) {
        t = -t;
    }
    c0 = func_00453C68(D_003980C8[b->from].a, D_003980C8[b->to].a, t);
    c1 = func_00453C68(D_003980C8[b->from].b, D_003980C8[b->to].b, t);
    func_L01_005A0228(owner, b->target, c0, c1, 0.23561946f);
}
