#include "game_mode_queries.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 state;
    u8 pad4[0x14];
    s8 unk18;
    u8 pad19[3];
    f32 pulse;
    s8 unk20;
    u8 pad21[0xF];
    s32 open_amount;
    f32 unk34;
    u8 pad38[0x38];
    s32 unk70;
    u8 pad74[4];
    s32 unk78;
    f32 unk7C;
    s32 selected_sector;
    u8 pad84[4];
    s32 unk88;
    u8 pad8C[8];
    s32 unk94;
    s32 dirty_flags;
    f32 unk9C;
    u8 padA0[0x14];
    s8 unkB4;
    u8 padB5[3];
} QuickSelect;

extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void quick_select_build_ui(void);
extern s32 gui_element_set_image_index(s32 handle, u32 resource);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern s32 weapon_is_owned_ntsc(u8 *arg0, s32 arg1);

extern s32 is_online_game;
extern s32 quick_select_widgets;
extern QuickSelect quick_select[];

/* Resets the current player's quick select wheel and builds its widgets and icons. */
void quick_select_reset(void) {
    s32 player;
    QuickSelect *menu;
    u8 *hero;
    s32 flag;
    s8 flag2;
    s32 i;

    flag = 0;
    player = gui_context_current();
    menu = &quick_select[player];
    hero = local_hero_get(player);
    menu->selected_sector = 4;
    menu->unk70 = -1;
    menu->unk78 = -1;
    menu->unk94 = -1;
    menu->unk7C = 905.3902f;
    menu->unk88 = 0;
    menu->open_amount = 0;
    menu->unk9C = ui_player_get_weapon_override_forward_ntsc(player);
    menu->pulse = 0.0f;
    menu->unkB4 = 0;
    menu->unk20 = 0;
    if (menu->unk9C == menu->pulse || ui_player_get_equipped_weapon_ntsc(player) != 1) {
        flag = 1;
    }
    menu->state = 0;
    menu->unk34 = flag;
    flag2 = 0;
    if (is_online_game != 1 && (weapon_is_owned_ntsc(*(u8 **)(hero + 0x26E4), 10) != 0 ||
            weapon_is_owned_ntsc(*(u8 **)(hero + 0x26E4), 9) != 0)) {
        flag2 = 1;
    }
    menu->unk18 = flag2;
    quick_select_build_ui();
    i = 0;
    gui_element_set_image_index(ui_id_offset(&quick_select_widgets, 0x34), 0x7581);
    do {
        gui_element_set_image_index(ui_id_offset(&quick_select_widgets, i + 0x28), 0x7581);
        i++;
    } while (i < 2);
    i = 0;
    do {
        gui_element_set_image_index(ui_id_offset(&quick_select_widgets, i + 0x18), 0x7581);
        i++;
    } while (i < 9);
    quick_select[player].dirty_flags = 0x3FF;
}
