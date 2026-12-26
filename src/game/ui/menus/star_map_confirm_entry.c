#include "common.h"
#include "object_record_lookup.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 text_get(s32);
extern void challenge_start(s32 arg0);
extern void ui_play_sound(s32 arg0);
extern void pause_menu_request_open_sound(void);
extern void ui_menu_push_page(s32 arg0, s32 arg1);
extern void ui_player_leave_menu(s32 arg0, s32 arg1);
extern void ui_message_box_open(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
extern void star_map_finish(void);
extern s32 cup_get_start_challenge(s32);
extern s32 gui_context_current(void);
extern void star_map_prompt_callback(s32);
extern s32 current_challenge_index;
extern s32 current_level;
extern u8 level_progress[];
extern s32 D_00241B00[];
extern char star_map_menus[];

typedef struct {
    u8 locked;
    u8 b1;
    u8 b2;
    u8 b3;
    s32 destination_id;
    s32 is_cup;
} StarMapDestination;

typedef struct {
    s32 unk0;
    s32 unk4;
    StarMapDestination *p;
    s32 pad[3];
} ListRow;

s32 star_map_saved_selection = 0;
u8 D_0021F938 = 0;
u8 D_0021F939 = 0;
u8 D_0021F93A = 0;

/* Handles confirm on the selected destination: rejects locked entries, shows a message box when
   travel is not allowed, or records the choice and starts the trip or the cup. */
void star_map_confirm_entry(void) {
    s32 player;
    char *menu;
    char *list;
    ListRow *entry;
    s32 idx;
    StarMapDestination *item;
    s32 saved;
    s32 mode;
    s32 state;
    s32 count;
    s32 n;
    s32 a;
    s32 b;
    s32 r;
    void **obj;
    void (*fn)(void);

    player = gui_context_current();
    menu = star_map_menus + player * 600;
    list = menu + 0x1EC;
    if (*(s32 *)(list + 0x50) <= 0) {
        return;
    }
    idx = *(s32 *)(list + 0x54);
    if (idx < 0) {
        entry = 0;
    } else {
        entry = (ListRow *)(*(s32 *)(list + 0x34) + idx * 0x18);
    }
    item = entry->p;
    saved = *(s32 *)(menu + 0x240);
    if (item->locked != 0) {
        ui_play_sound(4);
        return;
    }
    n = 20;
    a = level_progress[0x69];
    if (a > 0) {
        b = level_progress[0x1C5];
    }
    if (a <= 0 || b <= 0) {
        pause_menu_request_open_sound();
        D_0021F93A = 0;
        D_0021F939 = 0;
        D_0021F938 = 0;
        ui_player_leave_menu(player, -1);
        return;
    }
    count = 1;
    mode = current_level % n;
    state = current_challenge_index;
    if (item->is_cup == 0) {
        count = item->destination_id;
    }
    ui_play_sound(7);
    if ((mode == 1 && !((state < 9 && D_00241B00[0] == 0) || item->is_cup != 1 || item->destination_id != 0))
        || (mode != 1 && item->is_cup == 1)) {
        ui_message_box_open(4, (const char *)text_get(0x362E), star_map_prompt_callback, 3, 0, 0, 0, -1.0f);
        return;
    }
    if (item->b2 == 0 || (mode == 1 && item->is_cup == 1 && item->destination_id != 0) || mode == count % 20) {
        star_map_saved_selection = saved;
        D_0021F938 = 1;
        D_0021F939 = 1;
        if (item->is_cup == 1) {
            r = cup_get_start_challenge(count);
            if (mode == 1 && (current_challenge_index < 8 || D_00241B00[0] != 0)) {
                ui_menu_push_page(player, 14);
                return;
            }
            obj = class_vtable_get(0x20A3, 0x10, 0x1C);
            if (obj != 0) {
                fn = (void (*)(void))obj[6];
                if (fn != 0) {
                    fn();
                }
            }
            challenge_start(r);
            star_map_finish();
        } else {
            ui_menu_push_page(player, 2);
        }
    } else if (item->is_cup == 1) {
        ui_message_box_open(player, (const char *)text_get(0x362E), star_map_prompt_callback, 3, 0, 0, 0, -1.0f);
    } else {
        ui_message_box_open(player, (const char *)text_get(0x3056), star_map_prompt_callback, 3, 0, 0, 0, -1.0f);
    }
}
