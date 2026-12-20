/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/game/0054C330.c, with the US names. */
#include "common.h"
typedef struct {
    s32 f0, type, level, total;
} Data;
typedef struct {
    u8 pad[0x21];
    u8 a, b, c, d, e;
    u8 pad26[0x10];
    s16 total;
} State;
extern State D_00171B40;
s32 func_0054ADC8(Data *p)
{
    if (p->type == 1 && D_00171B40.a < p->level)
        return 0;
    if (p->type == 2 && D_00171B40.b < p->level)
        return 0;
    if (p->type == 3 && D_00171B40.c < p->level)
        return 0;
    if (p->type == 4 && D_00171B40.d < p->level)
        return 0;
    if (p->type == 5 && D_00171B40.e < p->level)
        return 0;
    return D_00171B40.total >= p->total;
}
