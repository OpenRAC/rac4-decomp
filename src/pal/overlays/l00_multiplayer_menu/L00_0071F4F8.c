#include "common.h"

typedef struct Item Item;

typedef struct ItemVt {
    char pad0[0x10];
    void (*f10)(Item *);
    u8 pad14[8];
    void (*f1C)(Item *);
    void (*f20)(Item *, s32, s32);
} ItemVt;

struct Item {
    u8 pad00[4];
    s32 f4;
    u8 pad08[0x50];
    ItemVt *f58;
};

typedef struct Menu {
    u8 pad00[0xC];
    Item *fC;
    u8 pad10[0xAC - 0x10];
    s32 fAC;
    Item *fB0[(0x230 - 0xB0) / 4];
    s32 f230;
    u8 pad234[4];
    u32 f238;
} Menu;

extern s32 func_L00_0071B9B0(Menu *menu);
extern void func_00476080(s32 *, f32, f32);
extern void func_L00_005E64A8(s32);

s32 D_L00_00220E54 = 0;
u8 D_L00_00220E58 = 0;

/* Call each entry's close handler, refresh the selection, and reset the fade state. */
void func_L00_0071F230(Menu *menu) {
    s32 i;
    s32 index;
    Item *item;

    for (i = 0; i < menu->fAC; i++) {
        menu->fB0[i]->f58->f10(menu->fB0[i]);
    }
    func_L00_0071B9B0(menu);
    index = menu->f230;
    if (index >= 0) {
        item = menu->fB0[index];
        item->f58->f20(item, 5, 0);
    }
    D_L00_00220E58 = 0;
    menu->f238 = 0xFFFFFFFFu;
}

void func_L00_0071F4F8(Menu *menu) {
    s32 i;

    if (menu->fC != NULL) {
        menu->fC->f58->f1C(menu->fC);
    }
    if (D_L00_00220E58 != 0) {
        func_00476080(&D_L00_00220E54, 0.0f, 0.0779220834f);
    } else {
        func_00476080(&D_L00_00220E54, 1.0f, 0.0779220834f);
    }
    for (i = 0; i < menu->fAC; i++) {
        menu->fB0[i]->f58->f1C(menu->fB0[i]);
    }
}

s32 func_L00_0071F750(Menu *menu, s32 index, s32 reason) {
    s32 previous = menu->f230;

    if (previous >= 0) {
        Item *item = menu->fB0[previous];
        if (item->f4 >= 4) {
            item->f58->f20(item, 4, 0);
        }
    }

    menu->f230 = index;
    if (index >= 0) {
        Item *item = menu->fB0[index];
        if (item->f4 >= 4) {
            item->f58->f20(item, 5, reason);
        } else {
            menu->f230 = -1;
        }
    }

    func_L00_005E64A8(1);
    return previous;
}
