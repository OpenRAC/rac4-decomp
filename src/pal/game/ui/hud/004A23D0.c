/* cflags: -ffast-math */
#include "common.h"

typedef struct Type2 {
    u8 pad0[0x10];
    f32 f10;
    u8 pad14[4];
} Type2;

typedef struct Type1 {
    u8 pad0[0x34];
    Type2 *f34;
    u8 pad38[8];
    f32 f40;
    u8 pad44[0xC];
    s32 f50;
    s32 f54;
    s32 f58;
    f32 f5C;
} Type1;

void func_004A0D78(Type1 *p, f32 *a, f32 *b, f32 *c, f32 *d, s32 mode);

/* Calls func_004A0D78 for its fourth output h, then sets p->f5C to the larger of min(-(p->f40 - h), 0)
 * and min(h * 0.5 + the f10 of row p->f54, 0); 0 when p has no rows. */
void func_004A23D0(Type1 *p)
{
    f32 a;
    f32 b;
    f32 lo;
    f32 h;

    if (p->f50 != 0) {
        func_004A0D78(p, &a, &a, &a, &b, 0);
        h = b;
        lo = p->f40 - h;
        h *= 0.5f;
        h += p->f34[p->f54].f10;
        lo = -lo;
        lo = (lo < 0.0f) ? lo : 0.0f;
        h = (h < 0.0f) ? h : 0.0f;
        p->f5C = (lo > h) ? lo : h;
    } else {
        p->f5C = 0.0f;
    }
}
