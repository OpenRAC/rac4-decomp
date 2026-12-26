#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 level_get_cup(u32 kind);
extern s32 level_count_completed_optional_challenges(s32 arg0);
extern s32 level_count_optional_challenges(s32 arg0);
extern s32 challenge_set_count_completed(u32 arg0);
extern s32 challenge_set_size(u32 value);
extern s32 gui_context_current(void);

extern s32 current_level;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 current_challenge_index;

typedef struct {
    s32 f0;
    s32 destination_id;
    s32 f8;
} StarMapDestination;

typedef struct {
    s32 f0;
    s32 f4;
    StarMapDestination *f8;
    u8 fC[0xC];
} ListRow;

typedef struct {
    u8 f0[0x34];
    ListRow *rows;
    u8 f38[0x18];
    s32 row_count;
    s32 selected;
} ScrollList;

typedef struct {
    u8 f0[0x1EC];
    ScrollList destination_list;
    u8 f244[0x14];
} StarMapMenu;

extern StarMapMenu star_map_menus_short[];

static inline s32 get_count(ScrollList *list) {
    return list->row_count;
}

static inline ListRow *get_entry(ScrollList *list, s32 idx) {
    if (idx < 0) {
        idx = list->selected;
    }
    if (idx < 0) {
        return NULL;
    }
    return &list->rows[idx];
}

/* When the current level or active cup still has challenges left, returns the index of its list
   entry, or -1. */
s32 star_map_find_current_unfinished(void) {
    s32 found = -1;
    s32 first = 1;
    StarMapMenu *menu;
    s32 cup;
    s32 unfinished;
    s32 i;

    menu = &star_map_menus_short[gui_context_current()];
    cup = level_get_cup(current_challenge_index);
    if (cup == -1) {
        unfinished = level_count_optional_challenges(current_level) > level_count_completed_optional_challenges(current_level);
    } else {
        unfinished = challenge_set_size(cup) > challenge_set_count_completed(cup);
    }
    if (unfinished) {
        for (i = 0; i < get_count(&menu->destination_list); i++) {
            StarMapDestination *item = get_entry(&menu->destination_list, i)->f8;
            if (item->f8 == 0) {
                s32 val = item->destination_id;
                if (is_online_game == 0 && D_0021EDD8 == 1) {
                    val += 0x14;
                }
                if (val == current_level) {
                    found = i;
                }
            } else if (item->destination_id == cup && first) {
                found = i;
                first = 0;
            }
        }
    }
    return found;
}
