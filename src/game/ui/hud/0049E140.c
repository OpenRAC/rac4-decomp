#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 D_00307074[];
extern s32 D_00307220[];
extern s32 *hero_count_ptr;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 gui_context_current(void);
extern s32 *local_hero_get(s32);
extern f32 ui_value_approach_quick(void *, s32);
extern void func_0049E2B8(s32);
extern void func_0049E478(s32);
extern void func_00497438(s32, s32, s32);

/* Updates the current context's message box: eases its fade, handles input while open and keeps
   the players' menus locked while it is visible. */
void func_0049E140(void) {
    s32 context = gui_context_current();
    s32 *box;
    s32 *hero;

    if (context == 4) {
        box = D_00307074;
    } else {
        box = D_00307220 + context * 0x80;
    }
    hero = local_hero_get(context);
    if (ui_value_approach_quick(box + 1, ((u8 *)box)[0]) == 0.0f) {
        if (((u8 *)box)[0] != 0 && ((u8 *)box)[0x1C] == 0) {
            func_0049E2B8(context);
        }
    } else {
        func_0049E478(context);
    }
    if (*(f32 *)(box + 1) == 0.0f) {
        return;
    }
    if (context == 4) {
        for (context = 0; context < *hero_count_ptr; context++) {
            func_00497438(context, 3, 4);
        }
        return;
    }
    *(s16 *)((u8 *)hero + 0x3BA) = 3;
    func_00497438(context, 3, 4);
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        func_00497438((u32)context < 1, 3, 4);
    }
}
