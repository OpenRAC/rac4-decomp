/* cflags: -fmove-all-movables */
/* PAL donor: src/pal/overlays/l00_multiplayer_menu/ui/screens/L00_00722690.c at 85133d8c51d323f619893ba19fe17d02fe3edb9a. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;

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

extern s32 libc_strlen(const char *);
extern void text_from_utf8_n_mp(s32, s32, s32);
extern f32 func_L00_0069C148(s32);
extern void text_copy_truncated(char *, const char *, s32, f32, f32, f32);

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
void func_L00_0071E6D0(Menu *screen) {
    char *names[64];
    Grp *group = NULL;
    Lst *lists = ((Ctx *)mp_session)->x38;
    s32 selected_id;
    s32 selected;
    s32 i, j, idx;

    if (lists->x0 && lists->x4 >= 0)
        group = &lists->grp[lists->x4];
    if (group == NULL || lists->x10 == screen->generation)
        return;
    screen->generation = lists->x10;
    screen->count = group->x4;
    if (screen->count > 64) screen->count = 64;
    for (i = 63; i >= 0; i--) {
        names[i] = D_L00_004D76E0[i];
    }
    selected_id = -1;
    idx = screen->list->x58->xA8(screen->list);
    if (idx != -1) selected_id = screen->ids[idx];
    selected = 0;
    for (j = 0; j < screen->count; j++) {
        Item *it = group->x8[j];
        f32 scale;
        text_from_utf8_n_mp((s32)D_L00_004D86E0[j], (s32)it->x20, libc_strlen(it->x20));
        scale = screen->list->x58->x120(screen->list);
        text_copy_truncated(D_L00_004D76E0[j], D_L00_004D86E0[j], 0, scale, func_L00_0069C148(screen->mask | 0x2F), 0.95f);
        screen->ids[j] = it->x1C;
        screen->details[j] = it->details;
        if (selected_id == it->x1C) selected = j;
    }
    screen->list->x58->x80(screen->list, screen->count, names);
    screen->list->x58->xA4(screen->list, selected);
    if (screen->count > 0)
        screen->list->x58->x24(screen->list, 4, 0);
    else
        screen->list->x58->x24(screen->list, 3, 0);
}
