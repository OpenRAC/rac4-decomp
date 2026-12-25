/* C adapted from OpenRAC/rac3-decomp func_L00_00692918. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    char pad[0x30];
    u8 f34;
} Net0;

typedef struct {
    char pad[0x3C];
    Net0 *f3C;
} Session;

extern Session *mp_session;

typedef struct {
      u8 pad0[0x1C];
      s32 unk1C;
      s32 unk20;
      u8 pad24[0x19C];
      s32 unk1C0;
} Item;

typedef struct {
      s32 unk0;
      s32 count;
      Item **items;
} List;

typedef struct {
      s32 unk0;
      u8 pad4[0x4F4];
      u8 unk4F8;
      s32 unk4FC;
      u8 unk500;
      s32 unk504;
      s32 unk508;
      s32 unk50C;
      List lists[1];
} Net;

typedef struct Widget Widget;

typedef struct {
      u8 pad0[0x20];
      void (*unk20)(Widget *, s32, s32);
      u8 pad24[0x5C];
      void (*unk80)(Widget *, s32, char **);
      u8 pad84[0x20];
      void (*unkA4)(Widget *, s32);
      s32 (*unkA8)(Widget *);
} WidgetVtbl;

struct Widget {
      s32 unk0;
      s32 unk4;
      u8 pad8[0x50];
      WidgetVtbl *vtbl;
};

typedef struct {
      u8 pad0[0xB4];
      Widget *unkB4;
      u8 padB8[0x260 - 0xB8];
      s32 unk260;
      u8 unk264;
      u8 unk265;
      s32 unk268;
      s32 unk26C[16];
      char unk2AC[16][0x10];
      u8 pad3AC[5];
      u8 unk3B1;
      u8 pad3B2[0x4FD - 0x3B2];
      u8 unk4FD;
} S;

extern void func_L00_0076B4E8();
extern char *func_L00_0076C1F0();
extern void *libc_strcpy(void *, void *);
extern s32 libc_strlen(char *);
extern void text_from_utf8_n_mp(char *, char *, s32);

/* Refreshes the first list on the challenges screen: when the data revision changes, lists up to
   16 entries whose field +0x1C is the local player, showing the other player's name and keeping
   the selection. */
void func_L00_0071FD40(S *screen) {
    char *names[16];
    char bufs[16][0x50];
    Net *data = (Net *)mp_session->f3C;
    List *entries;

    s32 count = (data->unk504 != 0) ? data->unk50C : 0;
    s32 selected_id;
    s32 selected_row;
    s32 i;
    s32 j;
    s32 old;
    s32 id;

    if (screen->unk264 == 1) {
        if (data->unk500 != 0) {
            return;
        }
        if (screen->unk265 == 0 && screen->unk3B1 == 0 && screen->unk4FD == 0) {
            func_L00_0076B4E8(data, 0, 0);
            screen->unk265 = 1;
            screen->unk260 = data->unk508;
            screen->unk264 = 0;
        }
    }
    if (data->unk500 != 0) {
        return;
    }
    if (screen->unk265 == 0) {
        return;
    }
    if (data->unk508 == screen->unk260) {
        return;
    }
    entries = 0;
    if (data->unk4F8 != 0 && data->unk4FC >= 0) {
        entries = &data->lists[data->unk4FC];
    }
    screen->unk265 = 0;
    if (screen->unk264 == 1 && data->unk500 == 0) {
        func_L00_0076B4E8(data, 0, 0);
        id = data->unk508;
        screen->unk260 = id;
        screen->unk264 = 0;
    }
    if (entries == 0) {
        return;
    }
    id = data->unk508;
    if (id == screen->unk260) {
        return;
    }
    selected_id = -1;
    screen->unk260 = id;
    count = entries->count;
    screen->unk268 = 0;
    selected_row = 0;
    old = screen->unkB4->vtbl->unkA8(screen->unkB4);
    if (old != -1) {
        selected_id = screen->unk26C[old];
    }
    for (i = 0; i < count && screen->unk268 < 16; i++) {
        Item *item = entries->items[i];
        char *name;

        if (item->unk1C == data->unk0) {
            screen->unk26C[screen->unk268] = item->unk1C0;
            name = func_L00_0076C1F0(data, item->unk20, item->unk20);
            libc_strcpy(screen->unk2AC[screen->unk268], name + 0x20);
            names[screen->unk268] = screen->unk2AC[screen->unk268];
            if (selected_id == screen->unk26C[screen->unk268]) {
                selected_row = screen->unk268;
            }
            screen->unk268++;
        }
    }
    for (j = 0; j < screen->unk268; j++) {
        text_from_utf8_n_mp(bufs[j], names[j], libc_strlen(names[j]));
        names[j] = bufs[j];
    }
    screen->unkB4->vtbl->unk80(screen->unkB4, screen->unk268, names);
    screen->unkB4->vtbl->unkA4(screen->unkB4, selected_row);
    if (screen->unk268 > 0) {
        if (screen->unkB4->unk4 < 4) {
            screen->unkB4->vtbl->unk20(screen->unkB4, 4, 0);
        }
    } else {
        if (screen->unkB4->unk4 >= 4) {
            screen->unkB4->vtbl->unk20(screen->unkB4, 3, 0);
        }
    }
}
