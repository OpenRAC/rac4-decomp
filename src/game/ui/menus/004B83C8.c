#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct P_004B83C8 {
    u8 pad0[0x2F10];
    s32 unk2F10;
} P_004B83C8;

s32 D_0021F840 = 0;
s32 D_0021F868[2] = { 0 };
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 control_layout[];
extern s32 D_00171D50[][4];
extern s32 camera_invert_pitch[][10];
extern s32 options_menu_page;
extern s32 D_003D9390[];
extern s32 text_get(s32);
extern void func_00497980(s32);
extern s32 ui_id_offset(s32 *, s32);
extern void gui_element_set_text(s32, s32);
extern s32 gui_context_current(void);
extern P_004B83C8 *local_hero_get(s32);

/* Sets the text of the first option row from the current layout's setting in `camera_invert_pitch`,
   flipping the setting first when the argument is nonzero. */
void func_004B83C8(s32 toggle) {
    s32 player;
    s32 character;
    s32 layout;
    s32 *saved;
    s32 *live;
    s32 t;
    s32 s;

    player = gui_context_current();
    character = local_hero_get((is_online_game == 0 && D_0021EDD8 == 1) ? D_0021F840 != 1 : player)->unk2F10;
    layout = control_layout[character];
    saved = &camera_invert_pitch[layout][character];
    live = &D_00171D50[layout][character];
    if (toggle != 0) {
        t = (*saved & 1) ^ 1;
        *live = t;
        *saved = t;
        func_00497980(0x10);
    }
    s = ui_id_offset(&options_menu_page, D_003D9390[0]);
    gui_element_set_text(s, text_get(D_0021F868[*saved]));
}
