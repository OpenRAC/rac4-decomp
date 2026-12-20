/* cflags: -fmove-all-movables */
/* PAL donor: src/pal/overlays/l00_multiplayer_menu/L00_00722690.c at 85133d8c51d323f619893ba19fe17d02fe3edb9a. */
#include "common.h"
extern void *D_002233A4;

typedef struct { s32 words[35]; } Details;

typedef struct Item {
    u8 pad0[0x1C];
    s32 x1C;
    char x20[32];
    Details details;
} Item;

typedef struct Grp {
    u8 pad0[4];
    s32 x4;
    Item **x8;
} Grp;

typedef struct Lst {
    u8 x0;
    u8 pad1[3];
    s32 x4;
    u8 pad8[8];
    s32 x10;
    u8 pad14[0x28 - 0x14];
    Grp grp[1];
} Lst;

typedef struct Ctx {
    u8 pad0[0x38];
    Lst *x38;
} Ctx;

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x24];
    void (*x24)(VObj *, s32, s32);
    u8 pad28[0x80 - 0x28];
    void (*x80)(VObj *, s32, char **);
    u8 pad84[0xA4 - 0x84];
    void (*xA4)(VObj *, s32);
    s32 (*xA8)(VObj *);
    u8 padAC[0x120 - 0xAC];
    f32 (*x120)(VObj *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

extern s32 func_0011AB04(const char *);
extern void func_L00_005C17B0(s32, s32, s32);
extern f32 func_L00_0069C148(s32);
extern void func_L00_00764F88(char *, const char *, s32, f32, f32, f32);

extern char D_L00_004D76E0[][64];
extern char D_L00_004D86E0[][64];

typedef struct {
    u8 pad00[0xC0];
    VObj *list;
    u8 padC4[0x240 - 0xC4];
    s32 mask;
    u8 pad244[0x1C];
    s32 generation;
    s32 count;
    s32 ids[64];
    Details details[64];
} Menu;

/* Refresh the group list, keeping the previous selection by ID. */
void func_L00_0071E6D0(Menu *s) {
    char *names[64];
    Grp *g = NULL;
    Lst *l = ((Ctx *)D_002233A4)->x38;
    s32 current;
    s32 selected;
    s32 i, j, idx;

    if (l->x0 && l->x4 >= 0)
        g = &l->grp[l->x4];
    if (g == NULL || l->x10 == s->generation)
        return;
    s->generation = l->x10;
    s->count = g->x4;
    if (s->count > 64) s->count = 64;
    for (i = 63; i >= 0; i--) {
        names[i] = D_L00_004D76E0[i];
    }
    current = -1;
    idx = s->list->x58->xA8(s->list);
    if (idx != -1) current = s->ids[idx];
    selected = 0;
    for (j = 0; j < s->count; j++) {
        Item *it = g->x8[j];
        f32 scale;
        func_L00_005C17B0((s32)D_L00_004D86E0[j], (s32)it->x20, func_0011AB04(it->x20));
        scale = s->list->x58->x120(s->list);
        func_L00_00764F88(D_L00_004D76E0[j], D_L00_004D86E0[j], 0, scale, func_L00_0069C148(s->mask | 0x2F), 0.95f);
        s->ids[j] = it->x1C;
        s->details[j] = it->details;
        if (current == it->x1C) selected = j;
    }
    s->list->x58->x80(s->list, s->count, names);
    s->list->x58->xA4(s->list, selected);
    if (s->count > 0)
        s->list->x58->x24(s->list, 4, 0);
    else
        s->list->x58->x24(s->list, 3, 0);
}
