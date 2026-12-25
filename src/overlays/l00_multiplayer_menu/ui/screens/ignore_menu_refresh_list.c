#include "common.h"
#include "pal/global_002234A4.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;

typedef struct Item {
    u8 pad0[0x1C];
    s32 x1C;
    char x20[1];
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
    u8 pad14[0x30 - 0x14];
    Grp grp[1];
} Lst;

typedef struct Ctx {
    u8 pad0[0x4C];
    Lst *x4C;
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

typedef struct Self {
    u8 pad0[0xC0];
    VObj *xC0;
    u8 padC4[0x240 - 0xC4];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    s32 x260;
    s32 x264;
    s32 x268[1];
} Self;

extern char D_004E9818[][0x40];
extern char D_004EA818[][0x40];

extern s32 libc_strlen(char *);
extern void text_from_utf8_n_mp(s32, s32, s32);
extern f32 func_L00_0069C148(s32);
extern void text_copy_truncated(char *, const char *, s32, f32, f32, f32);

/* Refills the ignore list widget when the list's change count at +0x10 differs from the last one
   seen, keeping the same player selected. */
void ignore_menu_refresh_list(Self *menu)
{
    char *names[64];
    Lst *ignored;
    Grp *list;
    Item *entry;
    char *name;
    s32 i;
    s32 j;
    s32 row;
    s32 selected_id;
    s32 selected_row;
    f32 f;

    ignored = ((Ctx *)mp_session)->x4C;
    list = NULL;
    if (ignored->x0 != 0 && ignored->x4 >= 0) {
        list = &ignored->grp[ignored->x4];
    }
    if (list == NULL) return;
    if (ignored->x10 == menu->x260) return;
    menu->x260 = ignored->x10;
    for (j = 0; j < 64; j++) {
        names[j] = D_004E9818[j];
    }
    menu->x264 = list->x4;
    if (menu->x264 > 0x40) {
        menu->x264 = 0x40;
    }
    selected_id = -1;
    selected_row = 0;
    row = menu->xC0->x58->xA8(menu->xC0);
    if (row != -1) {
        selected_id = menu->x268[row];
    }
    for (i = 0; i < menu->x264; i++) {
        entry = list->x8[i];
        name = entry->x20;
        text_from_utf8_n_mp((s32)D_004EA818[i], (s32)name, libc_strlen(name));
        f = menu->xC0->x58->x120(menu->xC0);
        text_copy_truncated(D_004E9818[i], D_004EA818[i], 0, f, func_L00_0069C148(menu->x240 | 0x2F), 0.95f);
        menu->x268[i] = entry->x1C;
        if (selected_id == entry->x1C) {
            selected_row = i;
        }
    }
    menu->xC0->x58->x80(menu->xC0, menu->x264, names);
    menu->xC0->x58->xA4(menu->xC0, selected_row);
    if (menu->x264 > 0) {
        menu->xC0->x58->x24(menu->xC0, 4, 0);
    } else {
        menu->xC0->x58->x24(menu->xC0, 3, 0);
    }
}
