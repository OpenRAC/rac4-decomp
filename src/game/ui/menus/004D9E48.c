/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_00497980(s32);
s32 func_004D9DC0();
s32 func_004DB4B8();
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);

/* Opens the skin screen in menu context 0, plays a sound and creates its character models. */
void func_004D9E48(s32 player) {
    s32 previous_player;

    previous_player = gui_context_current();
    gui_context_select(0);
    func_00501498(func_004D9DC0());
    func_00505C90(func_004D9DC0());
    gui_context_select(previous_player);
    func_00497980(5);
    func_004DB4B8();
}
