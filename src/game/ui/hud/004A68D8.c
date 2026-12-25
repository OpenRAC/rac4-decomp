#include "game_mode_queries.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x14];
    s8 unk18;
    u8 pad19[3];
    f32 unk1C;
    s8 unk20;
    u8 pad21[0xF];
    s32 unk30;
    f32 unk34;
    u8 pad38[0x38];
    s32 unk70;
    u8 pad74[4];
    s32 unk78;
    f32 unk7C;
    s32 unk80;
    u8 pad84[4];
    s32 unk88;
    u8 pad8C[8];
    s32 unk94;
    s32 unk98;
    f32 unk9C;
    u8 padA0[0x14];
    s8 unkB4;
    u8 padB5[3];
} Type308108;

extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_004A9990(void);
extern s32 gui_element_set_image_index(s32 handle, u32 resource);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern s32 func_00548DA0(u8 *arg0, s32 arg1);

extern s32 is_online_game;
extern s32 D_00221650;
extern Type308108 quick_select[];

/* Resets the current player's quick select wheel and builds its widgets and icons. */
void func_004A68D8(void) {
    s32 player;
    Type308108 *menu;
    u8 *hero;
    s32 flag;
    s8 flag2;
    s32 i;

    flag = 0;
    player = gui_context_current();
    menu = &quick_select[player];
    hero = local_hero_get(player);
    menu->unk80 = 4;
    menu->unk70 = -1;
    menu->unk78 = -1;
    menu->unk94 = -1;
    menu->unk7C = 905.3902f;
    menu->unk88 = 0;
    menu->unk30 = 0;
    menu->unk9C = func_00496BF0(player);
    menu->unk1C = 0.0f;
    menu->unkB4 = 0;
    menu->unk20 = 0;
    if (menu->unk9C == menu->unk1C || func_00498120(player) != 1) {
        flag = 1;
    }
    menu->unk0 = 0;
    menu->unk34 = flag;
    flag2 = 0;
    if (is_online_game != 1 && (func_00548DA0(*(u8 **)(hero + 0x26E4), 10) != 0 ||
            func_00548DA0(*(u8 **)(hero + 0x26E4), 9) != 0)) {
        flag2 = 1;
    }
    menu->unk18 = flag2;
    func_004A9990();
    i = 0;
    gui_element_set_image_index(ui_id_offset(&D_00221650, 0x34), 0x7581);
    do {
        gui_element_set_image_index(ui_id_offset(&D_00221650, i + 0x28), 0x7581);
        i++;
    } while (i < 2);
    i = 0;
    do {
        gui_element_set_image_index(ui_id_offset(&D_00221650, i + 0x18), 0x7581);
        i++;
    } while (i < 9);
    quick_select[player].unk98 = 0x3FF;
}
