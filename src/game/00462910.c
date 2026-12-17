/* cflags: */
/* C from the PAL source src/pal/game/00463150.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct {
    u64 a;
    u64 b;
    u64 c;
} Ent;

extern u64 D_00241B60[];
extern Ent D_00241CE0[];
extern Ent D_00241CF8[];
extern s32 D_001DFD00[];

void func_00462910(u64 *p, s32 w, s32 h, s32 x, s32 y, s32 index) {
    Ent *e;
    u64 a = ((Ent *)D_00241B60)[index].a;
    u64 b = D_00241B60[index * 3 + 1];
    u64 c = D_00241B60[index * 3 + 2];

    if (index >= 0) {
        p[0] = (b & 0x1C) | 0x20 | ((u64)h << 6) | ((u64)w << 32);
        p += 2;
        p[0] = x | ((u64)y << 2) | ((u64)index << 24);
        p += 2;
        p[0] = a;
        p[2] = c;
    } else if (index < -1) {
        e = D_00241CE0;
        if (index == -3) {
            e = D_00241CF8;
        }
        p[0] = ((u64)h << 6) | 0x20 | ((u64)w << 32);
        p += 2;
        p[0] = 5;
        p += 2;
        p[0] = e->a;
        p[2] = e->c;
    } else {
        p[0] = ((u64)h << 6) | 0x20 | ((u64)w << 32);
        p += 2;
        p[0] = 5;
        p += 2;
        p[0] = (u64)((D_001DFD00[0] >> 8) | 0x0C004000) | 0x80000004C0000000ULL;
        p[2] = 0;
    }
}
