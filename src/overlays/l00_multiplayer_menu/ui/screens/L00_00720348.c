/* cflags: -mvu0-use-vf0-vf11 */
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
    u8 pad0[0xC4];
    Widget *list;
    u8 padC8[0x265 - 0xC8];
    u8 f265;
    u8 pad266[0x3B1 - 0x266];
    u8 f3B1;
    u8 pad3B2[0x4F8 - 0x3B2];
    s32 serial;
    u8 dirty;
    u8 waiting;
    s32 count;
    s32 ids[16];
    char names[16][0xC8];
    u8 incoming[16];
    s32 challengers[16];
    s32 contacts[16];
    char contactNames[16][0xF];
} S;

typedef struct {
    char pad0[0x20];
    char name[0x20];
    s32 f40;
    char f44[0x20];
} Info;

extern void func_L00_0076B4E8();
extern char *func_L00_0076C1F0();
extern void *libc_strcpy(void *, void *);
extern s32 libc_strlen(char *);
extern void text_from_utf8_n_mp(char *, char *, s32);

/* Keeps the menu's list of challenges up to date: asks for a new list when one is wanted, and once it has arrived
 * copies up to 16 entries (id, name, direction, contact), keeps the old selection and fills the list widget. */
void func_L00_00720348(S *menu) {
    char *names[16];
    char bufs[16][0x50];
    Net *net = (Net *)mp_session->f3C;
    List *list;
    s32 cur;
    s32 sel;
    s32 i;
    s32 old;
    s32 j;
    s32 serial;

    if (menu->dirty == 1) {
        if (net->unk500) {
            return;
        }
        if (!menu->f265 && !menu->f3B1 && !menu->waiting) {
            func_L00_0076B4E8(net, 0, 1);
            menu->waiting = 1;
            serial = net->unk508;
            menu->dirty = 0;
            menu->serial = serial;
        }
    }
    if (net->unk500 == 0 && menu->waiting != 0 && net->unk508 != menu->serial) {
        list = 0;
        if (net->unk4F8 && net->unk4FC >= 0) {
            list = &net->lists[net->unk4FC];
        }
        menu->waiting = 0;
        if (list && net->unk508 != menu->serial) {
            menu->serial = net->unk508;
            menu->count = list->count;
            if (menu->count > 16) {
                menu->count = 16;
            }
            cur = -1;
            sel = 0;
            old = menu->list->vtbl->unkA8(menu->list);
            if (old != -1) {
                cur = menu->ids[old];
            }
            for (i = 0; i < menu->count; i++) {
                Item *item = list->items[i];

                menu->ids[i] = item->unk1C0;
                if (item->unk20 == net->unk0) {
                    Info *other = (Info *)func_L00_0076C1F0(net, item->unk1C, item->unk1C);
                    libc_strcpy(menu->names[i], other->name);
                    menu->incoming[i] = 0;
                    names[i] = menu->names[i];
                    menu->contacts[i] = other->f40;
                    libc_strcpy(menu->contactNames[i], other->f44);
                } else {
                    Info *other = (Info *)func_L00_0076C1F0(net, item->unk20, item->unk20);
                    libc_strcpy(menu->names[i], other->name);
                    names[i] = menu->names[i];
                    menu->incoming[i] = 1;
                    menu->challengers[i] = item->unk20;
                    menu->contacts[i] = other->f40;
                    libc_strcpy(menu->contactNames[i], other->f44);
                }
                if (cur == menu->ids[i]) {
                    sel = i;
                }
            }
            for (j = 0; j < menu->count; j++) {
                text_from_utf8_n_mp(bufs[j], names[j], libc_strlen(names[j]));
                names[j] = bufs[j];
            }
            menu->list->vtbl->unk80(menu->list, menu->count, names);
            menu->list->vtbl->unkA4(menu->list, sel);
            if (menu->count > 0) {
                if (menu->list->unk4 < 4) {
                    menu->list->vtbl->unk20(menu->list, 4, 0);
                }
            } else {
                if (menu->list->unk4 >= 4) {
                    menu->list->vtbl->unk20(menu->list, 3, 0);
                }
            }
        }
    }
}
