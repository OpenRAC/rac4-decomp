#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 func_004BFA60(u32 kind);
extern s32 func_004BF020(s32 kind);
extern s32 gui_context_current(void);

extern s32 current_level;
extern s32 current_challenge_index;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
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

extern TypeObj D_0030B358[];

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

/* On levels 1 and 21, returns the first new cup entry when the active cup is completed,
   otherwise the entry of the active cup; -1 elsewhere. */
s32 func_004BF8E0(void) {
    s32 found = -1;
    TypeObj *menu = &D_0030B358[gui_context_current()];
    s32 cup = func_004BFA60(current_challenge_index);
    s32 i;

    if (current_level == 1 || current_level == 0x15) {
        if (func_004BF020(cup)) {
            s32 first = 1;

            for (i = 0; i < get_count(&menu->f1EC); i++) {
                TypeItem *item = get_entry(&menu->f1EC, i)->f8;

                __asm__("" : : : "$8"); /* FAKEMATCH: no instruction; global-alloc gives the size 0x18 the first free register, $t0, which the disc leaves unused in the loop. */
                if (item->b2 != 0 && item->b0 == 0 && first) {
                    found = i;
                    first = 0;
                }
            }
        } else {
            for (i = 0; i < get_count(&menu->f1EC); i++) {
                TypeItem *item = get_entry(&menu->f1EC, i)->f8;
                if (item->f8 == 1 && item->f4 == cup) {
                    found = i;
                }
            }
        }
    }
    return found;
}
