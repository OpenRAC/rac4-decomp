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
    s32 destination_id;
    s32 is_cup;
} StarMapDestination;

typedef struct {
    s32 pad0;
    s32 pad4;
    StarMapDestination *item;
    u8 padC[0xC];
} ListRow;

typedef struct {
    u8 pad0[0x34];
    ListRow *rows;
    u8 pad38[0x1C];
    s32 selected;
} ScrollList;

extern void level_change_request(s32 arg0, s32 arg1, s32 arg2);
extern void challenge_start(s32 arg0);
extern void *class_vtable_get(s32 arg0, s32 arg1, s32 arg2);
extern void pause_menu_request_open_sound(void);
extern void star_map_finish(void);
extern s32 cup_get_start_challenge(u32 a);
extern s32 current_level;
extern s32 is_online_game;
extern s32 D_0021EE58;
extern char star_map_menus[];

static inline void func_004BEBF8_a(s32 mode, s32 arg) {
    Type1 *p;

    p = class_vtable_get(0x208A, 0, 0x14);
    if (p == NULL) {
        p = class_vtable_get(0x2766, 0, 0x14);
    }
    if (p != NULL && p->fn0 != NULL && p->fn8 != NULL && p->fn8() != 0) {
        p->fn0(mode, arg, 1);
    } else {
        level_change_request(mode, 1, arg);
    }
}

static inline void func_004BEBF8_b(s32 arg) {
    Type2 *p;

    p = class_vtable_get(0x20A3, 0x10, 0x1C);
    if (p != NULL && p->fn18 != NULL) {
        p->fn18();
    }
    challenge_start(arg);
}

/* Takes the current entry of the list at `star_map_menus` + 0x1EC and its record; the mode is 1, or 0x15 when
   `is_online_game` == 0 and D_0021EE58 == 1. Depending on record flags +2 and +8 and `current_level` % 20, calls
   the 0x208A (or 0x2766) object callback or level_change_request, level_change_request(mode, 1, -1), or the 0x20A3
   callback and `challenge_start`; `pause_menu_request_open_sound` first when flag +2 is clear; `star_map_finish` last. */
void star_map_travel(void) {
    char *menu;
    ScrollList *list;
    s32 selected;
    ListRow *entry;
    StarMapDestination *item;
    s32 mode;
    s32 planet_index;
    s32 target;
    s32 cup_value;

    menu = star_map_menus;
    list = (ScrollList *)(menu + 0x1EC);
    selected = list->selected;
    if (selected < 0) {
        entry = NULL;
    } else {
        entry = &list->rows[selected];
    }
    mode = 1;
    item = entry->item;
    if (is_online_game == 0) {
        if (D_0021EE58 == 1) {
            mode = 0x15;
        }
    }
    planet_index = current_level % 20;
    if (item->is_cup != 0) {
        target = mode;
    } else {
        target = item->destination_id;
    }
    if (item->is_cup != 0) {
        cup_value = cup_get_start_challenge(item->destination_id);
    } else {
        cup_value = 0;
    }
    if (item->unk2 != 0) {
        if (item->is_cup == 0) {
            func_004BEBF8_a(target, cup_value);
            star_map_finish();
        } else if (planet_index != 1) {
            level_change_request(target, 1, -1);
            star_map_finish();
        } else {
            func_004BEBF8_b(cup_value);
            star_map_finish();
        }
        return;
    }
    if (planet_index == 1) {
        pause_menu_request_open_sound();
        func_004BEBF8_b(cup_value);
        star_map_finish();
        return;
    }
    pause_menu_request_open_sound();
    func_004BEBF8_a(target, cup_value);
    star_map_finish();
}
