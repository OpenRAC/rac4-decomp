/* cflags: */
/* C from the PAL source src/pal/game/ui/hud/0045F378.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; } Group;
typedef struct { s16 f0; s16 f2; } Pair;
typedef struct { u32 address; u32 unknown4; } HudEntry;
typedef struct {
    u8 unknown0[0x10];
    Group *f10;
    Pair *f14;
    HudEntry *table2;
    HudEntry *table1;
} HudState;

extern HudState D_0023F430;
u8 D_0021EEF4 = 0;
extern s32 func_0045EB08(s32);

/* Looks up group id, and returns the index of its n-th element when both of its entries are loaded, else 0; a failed lookup sets D_0021EEF4, which disables later lookups. */
s32 func_0045EB60(s32 id, s32 n)
{
    s32 g;
    Group *grp;
    Pair *p;
    s32 idx;

    if (D_0021EEF4 == 0) {
        g = func_0045EB08(id);
        D_0021EEF4 = (u32)g >> 31;
        grp = (Group *)(g * 8 + (u32)D_0023F430.f10);
        if (grp->f0 == 0xFFFF || n >= grp->f2) {
            return 0;
        }
        idx = grp->f4 + n;
        p = (Pair *)(idx * 4 + (u32)D_0023F430.f14);
        if (!(D_0023F430.table1[p->f0].address & 0x80000000)) {
            return (D_0023F430.table2[p->f2].address & 0x80000000) ? 0 : idx;
        }
    }
    return 0;
}
