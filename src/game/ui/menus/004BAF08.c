#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void func_00497980(s32 arg0);
extern s32 func_004BAD90(s32 index);
extern void func_00501498(s32 arg0);
extern void gui_context_select(s32 a);
extern s32 gui_context_current(void);
extern void func_00505C90(s32 arg0);
extern s32 current_challenge_index;
extern u8 D_0021F939;
extern u8 D_0021F93A;

u8 D_0021F8E8 = 0;

/* Under the given player's context, registers and activates the challenge list screen; plays
   menu sound 5 unless suppressed, and may set D_0021F93A. */
void func_004BAF08(s32 player) {
    s32 saved_player;
    s32 flag;

    saved_player = gui_context_current();
    gui_context_select(player);
    func_00501498(func_004BAD90(player));
    func_00505C90(func_004BAD90(player));
    gui_context_select(saved_player);
    flag = D_0021F8E8;
    if (flag == 0) {
        func_00497980(5);
    } else {
        D_0021F8E8 = 0;
    }
    flag = current_challenge_index;
    if (flag == -1) {
        if (D_0021F939 == 0) {
            D_0021F93A = 1;
        }
    }
}
