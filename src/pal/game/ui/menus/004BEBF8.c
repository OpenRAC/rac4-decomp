#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 (*fn0)(s32, s32, s32);
    s32 pad4;
    s32 (*fn8)(void);
} Type1;

typedef struct {
    u8 pad0[0x18];
    void (*fn18)(void);
} Type2;

typedef struct {
    u8 pad0[2];
    u8 unk2;
    u8 pad3;
    s32 unk4;
    s32 unk8;
} Type3;

typedef struct {
    s32 pad0;
    s32 pad4;
    Type3 *unk8;
    u8 padC[0xC];
} Type4;

typedef struct {
    u8 pad0[0x34];
    Type4 *unk34;
    u8 pad38[0x1C];
    s32 unk54;
} Type5;

extern void func_0045CA60(s32 arg0, s32 arg1, s32 arg2);
extern void func_0046A290(s32 arg0);
extern void *class_vtable_get(s32 arg0, s32 arg1, s32 arg2);
extern void func_00498CF8(void);
extern void func_004BDD90(void);
extern s32 func_004BFCC8(u32 a);
extern s32 current_level;
extern s32 is_online_game;
extern s32 D_0021EE58;
extern char D_0030B358[];

static inline void func_004BEBF8_a(s32 mode, s32 arg) {
    Type1 *p;

    p = class_vtable_get(0x208A, 0, 0x14);
    if (p == NULL) {
        p = class_vtable_get(0x2766, 0, 0x14);
    }
    if (p != NULL && p->fn0 != NULL && p->fn8 != NULL && p->fn8() != 0) {
        p->fn0(mode, arg, 1);
    } else {
        func_0045CA60(mode, 1, arg);
    }
}

static inline void func_004BEBF8_b(s32 arg) {
    Type2 *p;

    p = class_vtable_get(0x20A3, 0x10, 0x1C);
    if (p != NULL && p->fn18 != NULL) {
        p->fn18();
    }
    func_0046A290(arg);
}

/* Takes the current entry of the list at D_0030B358 + 0x1EC and its record; the mode is 1, or 0x15 when
   `is_online_game` == 0 and D_0021EE58 == 1. Depending on record flags +2 and +8 and `current_level` % 20, calls
   the 0x208A (or 0x2766) object callback or func_0045CA60, func_0045CA60(mode, 1, -1), or the 0x20A3
   callback and func_0046A290; func_00498CF8 first when flag +2 is clear; func_004BDD90 last. */
void func_004BEBF8(void) {
    char *menu;
    Type5 *list;
    s32 selected;
    Type4 *entry;
    Type3 *item;
    s32 mode;
    s32 planet_index;
    s32 target;
    s32 cup_value;

    menu = D_0030B358;
    list = (Type5 *)(menu + 0x1EC);
    selected = list->unk54;
    if (selected < 0) {
        entry = NULL;
    } else {
        entry = &list->unk34[selected];
    }
    mode = 1;
    item = entry->unk8;
    if (is_online_game == 0) {
        if (D_0021EE58 == 1) {
            mode = 0x15;
        }
    }
    planet_index = current_level % 20;
    if (item->unk8 != 0) {
        target = mode;
    } else {
        target = item->unk4;
    }
    if (item->unk8 != 0) {
        cup_value = func_004BFCC8(item->unk4);
    } else {
        cup_value = 0;
    }
    if (item->unk2 != 0) {
        if (item->unk8 == 0) {
            func_004BEBF8_a(target, cup_value);
            func_004BDD90();
        } else if (planet_index != 1) {
            func_0045CA60(target, 1, -1);
            func_004BDD90();
        } else {
            func_004BEBF8_b(cup_value);
            func_004BDD90();
        }
        return;
    }
    if (planet_index == 1) {
        func_00498CF8();
        func_004BEBF8_b(cup_value);
        func_004BDD90();
        return;
    }
    func_00498CF8();
    func_004BEBF8_a(target, cup_value);
    func_004BDD90();
}
