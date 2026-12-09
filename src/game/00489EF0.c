#include "common.h"

typedef struct {
    s32 f0;
    f32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8  f18;
    u8  f19;
    u16 f1A;
    s32 f1C;
} Type1;

/* initialises a 0x20 byte structure */
void func_00489EF0(Type1 *p)
{
    p->f0 = 0;
    p->f4 = 64.0f;
    p->f8 = 0;
    p->fC = 0x800;
    p->f10 = 0;
    p->f14 = 0;
    p->f18 = 0;
    p->f19 = 0x1A;
    p->f1A = 0;
    p->f1C = -1;
}
