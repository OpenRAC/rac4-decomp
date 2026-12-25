/* Adapted from the exact PAL src/pal/game/system/00461ED0.c, with the NTSC-U sprite state bindings. */
#include "common.h"
#include "vu0.h"

typedef struct {
    u64 f0;
    s16 f8;
    s16 fA;
    u8 fC;
    u8 fD;
    s16 fE;
} Type1;

extern Type1 D_00237D40[];
extern s32 D_00221208;

/* Fills one 16-byte record per input quadruple: scaled origin, kind (0x14 when the size is negative) and log2 of the sizes. */
void func_00461690(s32 *src, s32 count)
{
    Type1 *p = D_00237D40;
    s32 x, y, w, h;

    for (D_00221208 = 0; D_00221208 < count; D_00221208++, p++) {
        x = *src++;
        y = *src++;
        w = *src++;
        h = *src++;
        p->fA = x >> 6;
        p->f8 = y >> 6;
        p->fE = 0x13;
        if (w < 0) {
            p->fE = 0x14;
            w = abs_asm(w);
            h = abs_asm(h);
        }
        p->fC = 30 - plzcw_asm(w);
        p->fD = 30 - plzcw_asm(h);
        p->f0 = 0;
    }
}
