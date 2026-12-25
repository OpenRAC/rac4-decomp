#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 func_004BFA60(u32 kind);
extern s32 func_004C0CD0(s32 arg0);
extern s32 func_004C0DD0(s32 arg0);
extern s32 func_004C0E80(u32 arg0);
extern s32 func_004C0F78(u32 value);
extern s32 gui_context_current(void);

extern s32 current_level;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 current_challenge_index;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} TypeItem;

typedef struct {
    s32 f0;
    s32 f4;
    TypeItem *f8;
    u8 fC[0xC];
} TypeEntry;

typedef struct {
    u8 f0[0x34];
    TypeEntry *f34;
    u8 f38[0x18];
    s32 f50;
    s32 f54;
} TypeList;

typedef struct {
    u8 f0[0x1EC];
    TypeList f1EC;
    u8 f244[0x14];
} TypeObj;

extern TypeObj D_30B358[];

static inline s32 get_count(TypeList *list) {
    return list->f50;
}

static inline TypeEntry *get_entry(TypeList *list, s32 idx) {
    if (idx < 0) {
        idx = list->f54;
    }
    if (idx < 0) {
        return NULL;
    }
    return &list->f34[idx];
}

/* When the current level or active cup still has challenges left, returns the index of its list
   entry, or -1. */
s32 func_004BF4F0(void) {
    s32 found = -1;
    s32 first = 1;
    TypeObj *menu;
    s32 cup;
    s32 unfinished;
    s32 i;

    menu = &D_30B358[gui_context_current()];
    cup = func_004BFA60(current_challenge_index);
    if (cup == -1) {
        unfinished = func_004C0DD0(current_level) > func_004C0CD0(current_level);
    } else {
        unfinished = func_004C0F78(cup) > func_004C0E80(cup);
    }
    if (unfinished) {
        for (i = 0; i < get_count(&menu->f1EC); i++) {
            TypeItem *item = get_entry(&menu->f1EC, i)->f8;
            if (item->f8 == 0) {
                s32 val = item->f4;
                if (is_online_game == 0 && D_0021EDD8 == 1) {
                    val += 0x14;
                }
                if (val == current_level) {
                    found = i;
                }
            } else if (item->f4 == cup && first) {
                found = i;
                first = 0;
            }
        }
    }
    return found;
}
