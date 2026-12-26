#include "common.h"
#include "object_record_lookup.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void pad_clear_history(void *arg0);
extern void pad_reset_input(void *o);
extern void ui_player_set_lock_owner(s32 i, s32 a, s32 b);
extern void ui_menu_open(s32 arg0);
extern void ui_menu_close(s32 arg0);
extern void gui_id_base_clear(s32 *a0);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern s32 is_online_game;
extern u8 D_0021EE18;
extern s32 game_state;
extern u8 ui_menu_states_short[];

/* Runs the menu screen state machine for the current player: state 0 waits and opens the menu,
   state 2 waits for the close request, and state 1 resets the controller and stops the screen. */
void ui_menu_screen_update(s32 screen) {
    s32 sp[7];
    s32 *var_a1;
    s32 *var_a1_2;
    s32 temp_a0;
    s32 temp_v0;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 var_a2;
    s32 var_a2_2;
    void *hero;
    u8 *menu;
    void *temp_v0_2;
    void (*fn)(void);

    temp_v0 = gui_context_current();
    hero = local_hero_get(temp_v0);
    menu = ui_menu_states_short + temp_v0 * 0x3C;
    switch (*(s32 *)(menu + 0x38)) {
    case 0:
        if (D_0021EE18 == 0 && is_online_game != 1) {
            if (game_state != 3) {
                return;
            }
        }
        temp_v0_2 = class_vtable_get(0x2120, 0, 0xC);
        if (temp_v0_2 != NULL) {
            fn = *(void (**)(void))temp_v0_2;
            if (fn != NULL) {
                fn();
            }
        }
        ui_menu_open(temp_v0);
        *(s32 *)(menu + 0x38) = 2;
        return;
    case 1:
        *(s16 *)((u8 *)hero + 0x3BA) = 5;
        ui_player_set_lock_owner(temp_v0, 5, 0);
        if (is_online_game == 1) {
            var_a2 = 0;
            var_a1 = sp;
            do {
                temp_v0_4 = var_a2 * 4;
                var_a2 += 1;
                *var_a1 = *(s32 *)((u8 *)*(void **)((u8 *)hero + 0x2F00) + temp_v0_4 + 0x354);
                var_a1 += 1;
            } while (var_a2 < 7);
            pad_reset_input(*(void **)((u8 *)hero + 0x2F00));
            pad_clear_history(*(void **)((u8 *)hero + 0x2F00));
            var_a2_2 = 0;
            var_a1_2 = sp;
            do {
                temp_v0_5 = var_a2_2 * 4;
                temp_a0 = *var_a1_2;
                var_a2_2 += 1;
                var_a1_2 += 1;
                *(s32 *)((u8 *)*(void **)((u8 *)hero + 0x2F00) + temp_v0_5 + 0x354) = temp_a0;
            } while (var_a2_2 < 7);
        } else {
            pad_reset_input(*(void **)((u8 *)hero + 0x2F00));
            pad_clear_history(*(void **)((u8 *)hero + 0x2F00));
        }
        if (*(s32 *)(menu + 0x4) == 0) {
            temp_v0_2 = class_vtable_get(0x2120, 0, 0xC);
            if (temp_v0_2 != NULL) {
                fn = *(void (**)(void))((u8 *)temp_v0_2 + 0x4);
                if (fn != NULL) {
                    fn();
                }
            }
            gui_id_base_clear((s32 *)screen);
        }
        return;
    case 2:
        *(s16 *)((u8 *)hero + 0x3BA) = 5;
        if (*(u8 *)(menu + 0x1) != 0) {
            ui_menu_close(temp_v0);
            *(s32 *)(menu + 0x38) = 1;
            *(u8 *)(menu + 0x1) = 0;
        }
        return;
    default:
        return;
    }
}
