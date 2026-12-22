/* C adapted from OpenRAC/rac3-decomp func_L00_00692918. */
#include "common.h"

typedef struct {
    s32 f0;
    char pad[0x30];
    u8 f34;
} Net0;

typedef struct {
    char pad[0x3C];
    Net0 *f3C;
} Session;

extern Session *D_002233A4;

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
extern void *func_0011A9EC(void *, void *);
extern s32 func_0011AB04(char *);
extern void func_L00_005C17B0(char *, char *, s32);

void func_L00_0071FD40(S *this) {
    char *names[16];
    char bufs[16][0x50];
    Net *net = (Net *)D_002233A4->f3C;
    List *list;

    s32 count = (net->unk504 != 0) ? net->unk50C : 0;
    s32 cur;
    s32 sel;
    s32 i;
    s32 j;
    s32 old;
    s32 id;

    if (this->unk264 == 1) {
        if (net->unk500 != 0) {
            return;
        }
        if (this->unk265 == 0 && this->unk3B1 == 0 && this->unk4FD == 0) {
            func_L00_0076B4E8(net, 0, 0);
            this->unk265 = 1;
            this->unk260 = net->unk508;
            this->unk264 = 0;
        }
    }
    if (net->unk500 != 0) {
        return;
    }
    if (this->unk265 == 0) {
        return;
    }
    if (net->unk508 == this->unk260) {
        return;
    }
    list = 0;
    if (net->unk4F8 != 0 && net->unk4FC >= 0) {
        list = &net->lists[net->unk4FC];
    }
    this->unk265 = 0;
    if (this->unk264 == 1 && net->unk500 == 0) {
        func_L00_0076B4E8(net, 0, 0);
        id = net->unk508;
        this->unk260 = id;
        this->unk264 = 0;
    }
    if (list == 0) {
        return;
    }
    id = net->unk508;
    if (id == this->unk260) {
        return;
    }
    cur = -1;
    this->unk260 = id;
    count = list->count;
    this->unk268 = 0;
    sel = 0;
    old = this->unkB4->vtbl->unkA8(this->unkB4);
    if (old != -1) {
        cur = this->unk26C[old];
    }
    for (i = 0; i < count && this->unk268 < 16; i++) {
        Item *item = list->items[i];
        char *name;

        if (item->unk1C == net->unk0) {
            this->unk26C[this->unk268] = item->unk1C0;
            name = func_L00_0076C1F0(net, item->unk20, item->unk20);
            func_0011A9EC(this->unk2AC[this->unk268], name + 0x20);
            names[this->unk268] = this->unk2AC[this->unk268];
            if (cur == this->unk26C[this->unk268]) {
                sel = this->unk268;
            }
            this->unk268++;
        }
    }
    for (j = 0; j < this->unk268; j++) {
        func_L00_005C17B0(bufs[j], names[j], func_0011AB04(names[j]));
        names[j] = bufs[j];
    }
    this->unkB4->vtbl->unk80(this->unkB4, this->unk268, names);
    this->unkB4->vtbl->unkA4(this->unkB4, sel);
    if (this->unk268 > 0) {
        if (this->unkB4->unk4 < 4) {
            this->unkB4->vtbl->unk20(this->unkB4, 4, 0);
        }
    } else {
        if (this->unkB4->unk4 >= 4) {
            this->unkB4->vtbl->unk20(this->unkB4, 3, 0);
        }
    }
}
