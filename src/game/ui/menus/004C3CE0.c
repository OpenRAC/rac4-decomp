#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 func_004978C0(s32);
extern void func_00497980(s32);
extern void func_0049C328(s32, s32, s32);
extern void func_0049C390(s32, s32);
extern void func_004C34D8(void);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32);
extern s32 alpha_mod_total_count(s32, s32);
extern s32 alpha_mod_allows_weapon(s32, s32);
extern u8 weapon_mod_menus[];

/* Looks for the first alpha mod the hero holds that fits the selected weapon; if there is one,
   switches to phase 2 and returns 1, else plays sound 4 and returns 0. */
s32 func_004C3CE0(void) {
    s32 i = 0;
    s32 found = 0;
    s32 context = gui_context_current();
    u8 *menu = weapon_mod_menus + context * 0x74;
    void *hero = local_hero_get(context);
    s32 weapon = func_004978C0(*(s32 *)(menu + 0xC));
    *(s32 *)(menu + 0x18) = -1;
    *(u8 *)(menu + 0x62) = 1;
    for (; i < 8; i++) {
        if (alpha_mod_total_count(*(s32 *)((u8 *)hero + 0x26E4), i + 1) > 0 && alpha_mod_allows_weapon(weapon, i + 1) != 0) {
            *(s32 *)(menu + 0x18) = i;
            break;
        }
    }
    if (*(s32 *)(menu + 0x18) >= 0) {
        found = 1;
        *(s32 *)menu = 2;
    }
    if (found) {
        func_00497980(0x13);
        if (*(u8 *)(menu + 0x62)) {
            func_0049C328(context, 3, 1);
            func_0049C390(context, 2);
        } else {
            func_0049C328(context, 2, 1);
            func_0049C390(context, 3);
        }
        func_004C34D8();
    } else {
        func_00497980(4);
    }
    return found;
}
