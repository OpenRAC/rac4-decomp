#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct State {
    u8 prefix[0x18];
    s32 alpha_cursor;
} State;
extern u16 D_001F628C[];
extern u8 weapon_mod_menus[];
extern s32 func_0045E478(s16 message, s16 id);
extern s32 func_00506BB8(void);
extern s32 func_00499120(s32 mode);
extern void func_004C52E0(void);
extern void func_004C4E40(void);
extern void func_004C4EF0(void);
extern void func_004C5020(void);
extern s32 func_004C4138(s32 level);
extern void func_004C45C8(s32 next);
extern void func_004C4D20(void);
extern void func_004985F0(s32 id);
extern void weapon_mod_menu_move_weapon_cursor(s32 next);
extern void func_004C4B08(void);

/* Handles the alpha mod phase: sets the button labels and acts on the menu event, including
   moving to the previous or next selectable mod and installing one. */
void func_004C5310(void)
{
    s32 lowest;
    s32 highest;
    State *menu;

    if (D_001F628C[0] != 0) {
        func_0045E478(0x2FAF, 0x684);
        func_0045E478(0x2FB0, 0x685);
        func_0045E478(0x2FB1, 0x686);
    }
    lowest = 0;
    menu = (State *)((u32)weapon_mod_menus + (u32)func_00506BB8() * 0x74u);
    highest = 7;
    switch (func_00499120(6)) {
    case 13:
        func_004C52E0();
        break;
    case 1:
        func_004C4E40();
        break;
    case 3:
        func_004C4EF0();
        break;
    case 4:
        func_004C5020();
        break;
    case 7:
        while (lowest < 8 && !func_004C4138(lowest)) {
            lowest++;
        }
        if (lowest < menu->alpha_cursor) {
            func_004C45C8(1);
            break;
        }
    case 2:
        func_004C4D20();
        break;
    case 8:
        while (highest >= 0 && !func_004C4138(highest)) {
            highest--;
        }
        if (menu->alpha_cursor < highest) {
            func_004C45C8(0);
        } else {
            func_004985F0(4);
        }
        break;
    case 9:
    case 10:
        weapon_mod_menu_move_weapon_cursor(1);
        func_004C4B08();
        break;
    case 11:
    case 12:
        weapon_mod_menu_move_weapon_cursor(0);
        func_004C4B08();
        break;
    }
}
