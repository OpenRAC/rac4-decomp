#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 mp_screen_input_selected_widget();
extern void mp_screen_set_hint(void *, u32);
extern void mp_player_details_set_player(void *arg0, s32 arg1, u8 arg2);
extern void mp_players_menu_show_player(void *arg0);
extern s32 mp_menu_play_sound(s32 identifier);
extern void mp_menu_scrollbar_place(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3);
extern void *mp_menu_manager;
extern s32 mp_listed_players_short[];

typedef s32 (*VFn0)(s32);
typedef s32 (*VFn1)(s32, s32);
typedef void (*VFn2)(s32, s32, s32);

/* Per-input update of the players page: refreshes the list and the selected player's details,
   lets the base page handle the input, and on confirm (7) acts on the selected button. */
s32 mp_players_menu_update(void *page, s32 input) {
    s32 o = (s32)page;
    s32 temp_s1;
    s32 temp_s0;
    s32 temp_a2;
    s32 temp_t2;
    s32 selected_row;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 handled;
    s32 entries_left;
    s32 player_id;
    s32 row;
    s32 *entry;
    void *temp_a0;

    temp_s1 = (*(VFn0 *)(*(s32 *)(*(s32 *)(o + 0xC0) + 0x58) + 0x90))(*(s32 *)(o + 0xC0));
    temp_s0 = (*(VFn0 *)(*(s32 *)(*(s32 *)(o + 0xC0) + 0x58) + 0x8C))(*(s32 *)(o + 0xC0));
    temp_a2 = (*(VFn0 *)(*(s32 *)(*(s32 *)(o + 0xC0) + 0x58) + 0x94))(*(s32 *)(o + 0xC0));
    temp_t2 = *(s32 *)(o + 0x240);
    mp_menu_scrollbar_place(temp_s1, temp_s0, temp_a2, temp_t2 | 0x23, temp_t2 | 0x24, temp_t2 | 0x22, temp_t2 | 0x21, temp_t2 | 0x1F);
    if ((*(VFn0 *)(*(s32 *)(*(s32 *)(o + 0xC0) + 0x58) + 0x94))(*(s32 *)(o + 0xC0)) > 0) {
        (*(VFn2 *)(*(s32 *)(*(s32 *)(o + 0xC0) + 0x58) + 0x24))(*(s32 *)(o + 0xC0), 4, 0);
        temp_v1 = *(s32 *)(o + 0x230);
        if (temp_v1 != -1) {
            temp_a0 = *(void **)((u8 *)page + (temp_v1 << 2) + 0xB0);
            mp_screen_set_hint(page, (*(u32 (**)(void *))((u8 *)*(void **)((u8 *)temp_a0 + 0x58) + 0x44))(temp_a0));
        } else {
            mp_screen_set_hint(page, 0xFFFFFFFF);
        }
        mp_players_menu_show_player(page);
    } else {
        (*(VFn2 *)(*(s32 *)(*(s32 *)(o + 0xC0) + 0x58) + 0x24))(*(s32 *)(o + 0xC0), 3, 0);
    }
    if (mp_screen_input_selected_widget(page, input) == 1) {
        return 1;
    }
    if (input == 7) {
        temp_v1 = *(s32 *)(o + 0x230);
        switch (temp_v1) {
        case 4:
            selected_row = (*(VFn0 *)(*(s32 *)(*(s32 *)(o + 0xC0) + 0x58) + 0xA8))(*(s32 *)(o + 0xC0));
            player_id = -1;
            row = 0;
            entry = mp_listed_players_short;
            entries_left = 0xC;
            do {
                temp_v1_2 = *entry;
                if (temp_v1_2 >= 0) {
                    player_id = ((row ^ selected_row) == 0) ? temp_v1_2 : player_id;
                    row += 1;
                }
                entries_left -= 1;
                entry += 6;
            } while (entries_left != 0);
            if (player_id != -1) {
                mp_player_details_set_player(*(void **)((u8 *)mp_menu_manager + 0xD8), player_id, 1);
                mp_menu_play_sound(0x49);
                *(s32 *)((u8 *)mp_menu_manager + 0x118) = 0x1D;
            }
            return 1;
        case 5:
            mp_menu_play_sound(0x46);
            *(s32 *)((u8 *)mp_menu_manager + 0x11C) = 3;
            return 1;
        case 6:
            mp_menu_play_sound(0x47);
            *(s32 *)((u8 *)mp_menu_manager + 0x11C) = 0x13;
            return 1;
        }
    }
    handled = mp_screen_input_selected_widget(page, input);
    temp_v1 = *(s32 *)(o + 0x230);
    if (temp_v1 != -1) {
        temp_a0 = *(void **)((u8 *)page + (temp_v1 << 2) + 0xB0);
        mp_screen_set_hint(page, (*(u32 (**)(void *))((u8 *)*(void **)((u8 *)temp_a0 + 0x58) + 0x44))(temp_a0));
    } else {
        mp_screen_set_hint(page, 0xFFFFFFFF);
    }
    return handled;
}
