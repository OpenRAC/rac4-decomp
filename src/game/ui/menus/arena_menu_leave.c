#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    void (*run)(s32, s32, s32);
    s32 f4;
    s32 (*is_available)(void);
} ArenaMenuAction;

extern void level_change_request(s32 arg0, s32 arg1, s32 arg2);
extern s32 message_voice_stop(void);
extern void challenge_start(s32 arg0);
extern void *class_vtable_get(s32 object_class, s32 selector, s32 unused);
extern void ui_player_set_mode(s32 arg0, s32 arg1);
extern void ui_menu_enter_pending_page(s32 arg0);
extern void ui_box_detach(s32 slot, s32 offset, s32 id, s32 mode);
extern void arena_menu_release_gui(void);
extern s32 gui_context_current(void);
extern s32 challenge_set_level_get(s32 arg0);

extern s32 current_level;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 challenge_menu_level;
extern s32 arena_menu_page_short;
extern u8 arena_menus_short[];

// Dispatches the selected item action for the active slot in `arena_menus_short` or cancels via `ui_menu_enter_pending_page`.
void arena_menu_leave(void) {
    s32 slot;
    u8 *ent;
    u8 *list;
    s32 idx;
    s32 cur;
    s32 raw;
    s32 target;
    u8 *item;
    s32 val;
    ArenaMenuAction *cb;

    message_voice_stop();
    slot = gui_context_current();
    ent = arena_menus_short + slot * 0x534;
    *(s32 *)(ent + 4) = 0;
    ui_box_detach(slot, 0, arena_menu_page_short, 0);
    arena_menu_release_gui();
    if (*(u8 *)(ent + 0xC) != 0) {
        list = ent + 0x4C8;
        idx = *(s32 *)(list + 0x54);
        raw = challenge_set_level_get(challenge_menu_level);
        if (is_online_game == 0 && D_0021EDD8 == 1) {
            target = raw + 0x14;
        } else {
            target = raw;
        }
        cur = idx;
        if (cur < 0) {
            cur = *(s32 *)(list + 0x54);
        }
        if (cur < 0) {
            item = 0;
        } else {
            item = *(u8 **)(list + 0x34) + cur * 0x18;
        }
        val = *(s32 *)(*(u8 **)(item + 8) + 4);
        if (current_level != target) {
            cb = (ArenaMenuAction *)class_vtable_get(0x208A, 0, 0x14);
            if (cb == 0) {
                cb = (ArenaMenuAction *)class_vtable_get(0x2766, 0, 0x14);
            }
            if (cb != 0 && cb->run != 0 && cb->is_available != 0 && cb->is_available() != 0) {
                cb->run(target, val, 1);
            } else {
                level_change_request(target, 1, val);
            }
        } else {
            challenge_start(val);
        }
        ui_player_set_mode(slot, 0);
    } else {
        ui_menu_enter_pending_page(slot);
    }
}
