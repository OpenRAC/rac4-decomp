#include "ui_object.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 func_00497810(u32 index);
extern void func_005026A8(s32 *, s32, s32);
extern s32 func_00505B70(s32 index, s32 handle);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 func_00506590(s32, u32);
extern s32 func_00506000(s32, s32);
extern s32 func_00505040(u32 id, s32 enabled);
extern s32 gui_element_get_position(s32, f32 *, f32 *);
extern s32 func_005052D0(s32, f32, f32);
extern s32 func_005062D0(u32, const char *);
extern void func_004B1758(void);
extern void func_004B26E0(void);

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

extern s32 D_00221828__pal;
extern Type1 ranked_scoreboard_state[];
extern char D_00309770[][6];
extern f32 D_003D1C08[];
extern Type2 D_003D9348[];

/* Picks the screen handler by mode, then sets up the widgets 0x18 and 0x19 and the four labels */
void func_004B2DC8(void)
{
    f32 pos[2];
    s32 mode;
    s32 i;

    mode = func_00497810(0);
    switch (mode) {
    case 0:
    case 2:
        func_005026A8(&D_00221828__pal, 0x15, -1);
        ranked_scoreboard_state[0].fC = func_004B1758;
        ranked_scoreboard_state[0].f10 = 0;
        break;
    case 1:
    case 3:
    case 4:
        func_005026A8(&D_00221828__pal, 0x16, -1);
        ranked_scoreboard_state[0].fC = func_004B26E0;
        ranked_scoreboard_state[0].f10 = 4;
        break;
    }
    func_00505B70(5, D_00221828__pal);
    func_00506590(ui_id_offset(&D_00221828__pal, 0x18), 0x7586);
    func_00506000(ui_id_offset(&D_00221828__pal, 0x18), 0);
    func_00505040(ui_id_offset(&D_00221828__pal, 0x18), 1);
    func_00504E68(ui_id_offset(&D_00221828__pal, 0x19), 1, 2);
    gui_element_get_position(ui_id_offset(&D_00221828__pal, 0x19), &pos[0], &pos[1]);
    func_005052D0(ui_id_offset(&D_00221828__pal, 0x19), pos[0] + D_003D1C08[mode], pos[1]);
    func_00506000(ui_id_offset(&D_00221828__pal, 0x19), 0);
    for (i = 0; i < 4; i++) {
        func_005062D0(ui_id_offset(&D_00221828__pal, D_003D9348[i].f10), D_00309770[i]);
    }
}
