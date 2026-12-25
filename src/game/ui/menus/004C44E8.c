#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct State {
    u8 prefix[0x18];
    s32 alpha_cursor;
} State;
extern u16 D_001F620C[];
extern u8 weapon_mod_menus[];
extern s32 func_0045DC60(s16 message, s16 id);
extern s32 gui_context_current(void);
extern s32 func_004983E8(s32 mode);
extern void func_004C44B8(void);
extern void func_004C4018(void);
extern void func_004C40C8(void);
extern void func_004C41F8(void);
extern s32 func_004C3310(s32 level);
extern void func_004C37A0(s32 next);
extern void func_004C3EF8(void);
extern void func_00497980(s32 id);
extern void weapon_mod_menu_move_weapon_cursor(s32 next);
extern void func_004C3CE0(void);

/* Handles the alpha mod phase: sets the button labels and acts on the menu event, including
   moving to the previous or next selectable mod and installing one. */
void func_004C44E8(void)
{
    s32 lowest;
    s32 highest;
    State *menu;

    if (D_001F620C[0] != 0) {
        func_0045DC60(0x2FAF, 0x684);
        func_0045DC60(0x2FB0, 0x685);
        func_0045DC60(0x2FB1, 0x686);
    }
    lowest = 0;
    menu = (State *)((u32)weapon_mod_menus + (u32)gui_context_current() * 0x74u);
    highest = 7;
    switch (func_004983E8(6)) {
    case 13:
        func_004C44B8();
        break;
    case 1:
        func_004C4018();
        break;
    case 3:
        func_004C40C8();
        break;
    case 4:
        func_004C41F8();
        break;
    case 7:
        while (lowest < 8 && !func_004C3310(lowest)) {
            lowest++;
        }
        if (lowest < menu->alpha_cursor) {
            func_004C37A0(1);
            break;
        }
    case 2:
        func_004C3EF8();
        break;
    case 8:
        while (highest >= 0 && !func_004C3310(highest)) {
            highest--;
        }
        if (menu->alpha_cursor < highest) {
            func_004C37A0(0);
        } else {
            func_00497980(4);
        }
        break;
    case 9:
    case 10:
        weapon_mod_menu_move_weapon_cursor(1);
        func_004C3CE0();
        break;
    case 11:
    case 12:
        weapon_mod_menu_move_weapon_cursor(0);
        func_004C3CE0();
        break;
    }
}
