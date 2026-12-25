#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 D_00307174[];
extern s32 D_00307320[];
extern s32 *hero_count_ptr;
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 func_00506BB8(void);
extern s32 *func_00511CC0(s32);
extern f32 ui_value_approach_quick(void *, s32);
extern void func_0049EFF0(s32);
extern void func_0049F1B0(s32);
extern void func_00498090(s32, s32, s32);

/* Updates the current context's message box: eases its fade, handles input while open and keeps
   the players' menus locked while it is visible. */
void func_0049EE78(void) {
    s32 context = func_00506BB8();
    s32 *box;
    s32 *hero;

    if (context == 4) {
        box = D_00307174;
    } else {
        box = D_00307320 + context * 0x80;
    }
    hero = func_00511CC0(context);
    if (ui_value_approach_quick(box + 1, ((u8 *)box)[0]) == 0.0f) {
        if (((u8 *)box)[0] != 0 && ((u8 *)box)[0x1C] == 0) {
            func_0049EFF0(context);
        }
    } else {
        func_0049F1B0(context);
    }
    if (*(f32 *)(box + 1) == 0.0f) {
        return;
    }
    if (context == 4) {
        for (context = 0; context < *hero_count_ptr; context++) {
            func_00498090(context, 3, 4);
        }
        return;
    }
    *(s16 *)((u8 *)hero + 0x3BA) = 3;
    func_00498090(context, 3, 4);
    if (is_online_game == 0 && D_0021EE58 == 1) {
        func_00498090((u32)context < 1, 3, 4);
    }
}
