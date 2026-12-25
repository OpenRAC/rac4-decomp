#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 func_004D20A8(s32);
void func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);
s32 difficulty_menu_initial_choice = 0;
typedef struct Type1 {char _p0[0x10];s32 on_choice;char _p14[8];} Type1;
extern Type1 difficulty_menu_screens[];

/* Registers the difficulty screen under the player's context and stores the initial difficulty
   and the callback that receives the choice. */
void func_004D2248(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s1;

    temp_s1 = gui_context_current();
    gui_context_select(arg0);
    func_00501498(func_004D20A8(arg0));
    func_00505C90(func_004D20A8(arg0));
    gui_context_select(temp_s1);
    difficulty_menu_initial_choice = arg2;
    difficulty_menu_screens[arg0].on_choice=arg1;
}
