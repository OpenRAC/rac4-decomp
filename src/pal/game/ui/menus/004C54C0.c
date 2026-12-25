#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct State {
    u8 prefix[0x14];
    s32 omega_cursor;
} State;
extern u16 D_001F6244[];
extern u8 weapon_mod_menus[];
extern s32 func_0045E478(s16 message, s16 id);
extern s32 func_00506BB8(void);
extern s32 func_00499120(s32 mode);
extern void func_004C52E0(void);
extern void func_004C49B0(void);
extern s32 func_004C4710(s32 level);
extern void func_004C4948(s32 next);
extern void func_004C4D20(void);
extern void func_004985F0(s32 id);
extern void weapon_mod_menu_move_weapon_cursor(s32 next);
extern void func_004C4A60(void);

/* Handles the omega mod phase: sets the button labels and acts on the menu event, including
   moving between selectable mods and applying one. */
void func_004C54C0(void)
{
    s32 lowest;
    s32 highest;
    State *menu;

    if (D_001F6244[0] != 0) {
        func_0045E478(0x2FA8, 0x67D);
        func_0045E478(0x2FA9, 0x67E);
        func_0045E478(0x2FAA, 0x67F);
        func_0045E478(0x2966, 0x2DD);
    }
    lowest = 0;
    menu = (State *)((u32)weapon_mod_menus + (u32)func_00506BB8() * 0x74u);
    highest = 9;
    switch (func_00499120(6)) {
    case 13:
        func_004C52E0();
        break;
    case 1:
        func_004C49B0();
    case 2:
    refresh:
        func_004C4D20();
        break;
    case 7:
        while (lowest < 9 && !func_004C4710(lowest)) {
            lowest++;
        }
        if (lowest < menu->omega_cursor) {
            func_004C4948(1);
        } else {
            goto refresh;
        }
        break;
    case 8:
        while (highest >= 0 && !func_004C4710(highest)) {
            highest--;
        }
        if (menu->omega_cursor < highest) {
            func_004C4948(0);
        } else {
            func_004985F0(4);
        }
        break;
    case 9:
    case 10:
        weapon_mod_menu_move_weapon_cursor(1);
        func_004C4A60();
        break;
    case 11:
    case 12:
        weapon_mod_menu_move_weapon_cursor(0);
        func_004C4A60();
        break;
    }
}
