#include "common.h"

#include "ui_object.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 func_00497810(u32 index);
extern void func_00501638(s32 *, s32, s32);
extern s32 func_00505B70(s32 index, s32 handle);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_image_index(s32, u32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_shadow(u32 id, s32 enabled);
extern s32 gui_element_get_position(s32, f32 *, f32 *);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_text(u32, const char *);
extern void func_004B1758(void);
extern void func_004B1850(void);

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    void (*fC)(void);
    s32 f10;
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Type2;

extern s32 D_00221728;
extern Type1 ranked_scoreboard_state[];
extern char D_00309670[][6];
extern f32 D_003D1B98[];
extern Type2 D_003D92D0[];

/* Picks the screen handler by mode, then sets up the widgets 0x18 and 0x19 and the four labels */
void func_004B1F38(void)
{
    f32 pos[2];
    s32 mode;
    s32 i;

    mode = func_00497810(0);
    switch (mode) {
    case 0:
    case 2:
        func_00501638(&D_00221728, 0x15, -1);
        ranked_scoreboard_state[0].fC = func_004B1758;
        ranked_scoreboard_state[0].f10 = 0;
        break;
    case 1:
    case 3:
    case 4:
        func_00501638(&D_00221728, 0x16, -1);
        ranked_scoreboard_state[0].fC = func_004B1850;
        ranked_scoreboard_state[0].f10 = 4;
        break;
    }
    func_00505B70(5, D_00221728);
    gui_element_set_image_index(ui_id_offset(&D_00221728, 0x18), 0x7586);
    gui_element_set_visible(ui_id_offset(&D_00221728, 0x18), 0);
    gui_element_set_shadow(ui_id_offset(&D_00221728, 0x18), 1);
    func_00504E68(ui_id_offset(&D_00221728, 0x19), 1, 2);
    gui_element_get_position(ui_id_offset(&D_00221728, 0x19), &pos[0], &pos[1]);
    gui_element_set_position(ui_id_offset(&D_00221728, 0x19), pos[0] + D_003D1B98[mode], pos[1]);
    gui_element_set_visible(ui_id_offset(&D_00221728, 0x19), 0);
    for (i = 0; i < 4; i++) {
        gui_element_set_text(ui_id_offset(&D_00221728, D_003D92D0[i].f10), D_00309670[i]);
    }
}
