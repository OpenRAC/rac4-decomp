#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 level_get_cup(u32 kind);
extern s32 cup_is_completed(s32 kind);
extern s32 gui_context_current(void);

extern s32 current_level;
extern s32 current_challenge_index;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    s32 cup_id;
    s32 f8;
} StarMapEntry;

typedef struct {
    s32 f0;
    s32 f4;
    StarMapEntry *f8;
    u8 fC[0xC];
} UiListRow;

typedef struct {
    u8 f0[0x34];
    UiListRow *rows;
    u8 f38[0x18];
    s32 row_count;
    s32 selected_row;
} UiList;

typedef struct {
    u8 f0[0x1EC];
    UiList list;
    u8 f244[0x14];
} StarMapMenu;

extern StarMapMenu star_map_menus[];

static inline s32 get_count(UiList *list) {
    return list->row_count;
}

static inline UiListRow *get_entry(UiList *list, s32 idx) {
    if (idx < 0) {
        idx = list->selected_row;
    }
    if (idx < 0) {
        return NULL;
    }
    return &list->rows[idx];
}

/* On levels 1 and 21, returns the first new cup entry when the active cup is completed,
   otherwise the entry of the active cup; -1 elsewhere. */
s32 star_map_find_cup_entry(void) {
    s32 found = -1;
    StarMapMenu *menu = &star_map_menus[gui_context_current()];
    s32 cup = level_get_cup(current_challenge_index);
    s32 i;

    if (current_level == 1 || current_level == 0x15) {
        if (cup_is_completed(cup)) {
            s32 first = 1;

            for (i = 0; i < get_count(&menu->list); i++) {
                StarMapEntry *item = get_entry(&menu->list, i)->f8;

                __asm__("" : : : "$8"); /* FAKEMATCH: no instruction; global-alloc gives the size 0x18 the first free register, $t0, which the disc leaves unused in the loop. */
                if (item->b2 != 0 && item->b0 == 0 && first) {
                    found = i;
                    first = 0;
                }
            }
        } else {
            for (i = 0; i < get_count(&menu->list); i++) {
                StarMapEntry *item = get_entry(&menu->list, i)->f8;
                if (item->f8 == 1 && item->cup_id == cup) {
                    found = i;
                }
            }
        }
    }
    return found;
}
