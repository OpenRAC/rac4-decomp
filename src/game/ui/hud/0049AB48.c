/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 func_0049A938(s32);
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);
extern s32 D_0021EDD4_[];
#define D_0021EDD4 (D_0021EDD4_[0])

/* Switches to a player's GUI context (context 0 outside game mode 1), resets and opens that
   context's screen from func_0049A938, then restores the context. */
void func_0049AB48(s32 player) {
    s32 context;
    s32 saved_context;

    context = ((is_online_game ^ 1) == 0) ? player : 0;
    saved_context = gui_context_current();
    gui_context_select(context);
    func_00501498(func_0049A938(context));
    func_00505C90(func_0049A938(context));
    gui_context_select(saved_context);
}
