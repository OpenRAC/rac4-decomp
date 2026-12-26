#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Item {
    u8 disabled;
    u8 pad1;
    u8 x2;
    u8 pad3;
    s32 x4;
    s32 x8;
} Item;

typedef struct Row {
    u8 prefix[8];
    Item *item;
    u8 rest[12];
} Row;

typedef struct List {
    u8 prefix[0x34];
    Row *rows;
    u8 rest38[0x18];
    s32 count;
    s32 selected;
} List;

typedef struct State {
    u8 prefix[0x1EC];
    List list;
} State;

typedef struct Hook {
    u8 pad0[0x18];
    void (*cb)(void);
} Hook;

s32 star_map_saved_selection = 0;
u8 D_0021F9D8 = 0;
u8 D_0021F9D9 = 0;
u8 D_0021F9DA = 0;
extern s32 current_challenge_index;
extern s32 current_level;
extern s32 D_00241C00[];
extern u8 level_progress[];
extern u8 star_map_menus[];

extern s32 gui_context_current_pal(void);
extern void ui_play_sound(s32);
extern void func_00499A30(void);
extern void ui_player_leave_menu(s32, s32);
extern const char *text_get(s32);
extern void ui_message_box_open(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
extern void star_map_prompt_callback(s32);
extern s32 cup_get_start_challenge(u32);
extern void ui_menu_push_page(s32, s32);
extern Hook *class_vtable_get_pal(s32, s32, s32);
extern void challenge_start_pal(s32);
extern void star_map_finish_pal(void);

/* Handles confirm on the selected destination: rejects locked entries, shows a message box when
   travel is not allowed, or records the choice and starts the trip or the cup. */
void star_map_confirm_entry(void) {
    s32 ctx;
    State *st;
    List *list;
    Row *row;
    Item *item;
    s32 val;
    s32 lvl;
    s32 cur;
    s32 target;
    s32 r;
    Hook *hook;
    s32 n;
    s32 k;
    s32 tw;

    ctx = gui_context_current_pal();
    st = (State *)((u32)star_map_menus + (u32)ctx * 0x258);
    list = &st->list;
    if (list->count <= 0) {
        return;
    }
    if (list->selected < 0) {
        row = 0;
    } else {
        row = (Row *)((u32)list->rows + (u32)list->selected * sizeof(Row));
    }
    item = row->item;
    val = *(s32 *)((u8 *)st + 0x240);
    if (item->disabled) {
        ui_play_sound(4);
        return;
    }
    tw = 20;
    n = level_progress[0x69];
    if (n <= 0 || (lvl = level_progress[0x1C5]) <= 0) {
        func_00499A30();
        D_0021F9DA = 0;
        D_0021F9D9 = 0;
        D_0021F9D8 = 0;
        ui_player_leave_menu(ctx, -1);
        return;
    }
    target = 1;
    lvl = current_level % tw;
    cur = current_challenge_index;
    if (item->x8 == 0) {
        target = item->x4;
    }
    ui_play_sound(7);
    if ((lvl == 1 && (cur >= 9 || D_00241C00[0] != 0) && item->x8 == lvl && item->x4 == 0) ||
        (lvl != 1 && item->x8 == 1)) {
        ui_message_box_open(4, text_get(0x362E), star_map_prompt_callback, 3, 0, 0, 0, -1.0f);
        return;
    }
    if (item->x2 == 0 || (lvl == 1 && item->x8 == lvl && item->x4 != 0) || lvl == target % 20) {
        star_map_saved_selection = val;
        D_0021F9D8 = 1;
        D_0021F9D9 = 1;
        k = item->x8;
        if (k == 1) {
            r = cup_get_start_challenge(target);
            if (lvl == k) {
                if (current_challenge_index < 8 || D_00241C00[0] != 0) {
                    ui_menu_push_page(ctx, 0xE);
                    return;
                }
            }
            hook = class_vtable_get_pal(0x20A3, 0x10, 0x1C);
            if (hook && hook->cb) {
                hook->cb();
            }
            challenge_start_pal(r);
            star_map_finish_pal();
            return;
        }
        ui_menu_push_page(ctx, 2);
        return;
    }
    if (item->x8 == 1) {
        ui_message_box_open(ctx, text_get(0x362E), star_map_prompt_callback, 3, 0, 0, 0, -1.0f);
    } else {
        ui_message_box_open(ctx, text_get(0x3056), star_map_prompt_callback, 3, 0, 0, 0, -1.0f);
    }
}
