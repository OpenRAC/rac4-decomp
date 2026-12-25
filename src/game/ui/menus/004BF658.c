#include "common.h"
#include "names/game.h"

s32 gui_context_current(void);

typedef struct {
    u8 *f0;
    u8 *f4;
    u8 *f8;
    u8 pad[0xC];
} Type2;

typedef struct {
    u8 pad0[0x34];
    Type2 *f34;
    u8 pad38[0x18];
    s32 f50;
    s32 f54;
} Type1;

static inline Type2 *entry_of(Type1 *list, s32 i)
{
    if (i < 0) {
        i = list->f54;
        if (i < 0) {
            return 0;
        }
    }
    return &list->f34[i];
}

typedef struct {
    u8 pad[0x1EC];
    Type1 f1EC;
    u8 pad2[0x258 - 0x1EC - sizeof(Type1)];
} Type3;

extern Type3 D_0030B358[];

/* Returns the index of the first planet entry with byte +2 set and byte 0 clear, or -1. */
s32 func_004BF658(void)
{
    Type3 *menu;
    Type1 *list;
    s32 i;
    s32 found;
    s32 first;
    u8 *item;

    menu = &D_0030B358[gui_context_current()];
    found = -1;
    first = 1;
    list = &menu->f1EC;
    for (i = 0; i < list->f50; i++) {
        __asm__("" : : : "$9"); /* FAKEMATCH: no instruction; global-alloc gives the size 0x18 the first free register, $t1, which the disc leaves unused in the loop. */
        item = entry_of(&menu->f1EC, i)->f8;
        if (item[2] != 0 && item[0] == 0 && first) {
            found = i;
            first = 0;
        }
    }
    return found;
}
