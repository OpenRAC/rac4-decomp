/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

s32 func_0049B378();
s32 func_0049B3D8(s32);
s32 func_00501498(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 func_00505C90(s32);
extern s32 *hero_count_ptr;

/* Resets and opens the widget screen of every player and the shared one (context 4). */
void func_0049B748(void) {
    s32 saved_context;
    s32 temp_v0;
    s32 player;

    player = 0;
    saved_context = gui_context_current();
    if (*hero_count_ptr > 0) {
        do {
            gui_context_select(player);
            func_00501498(func_0049B3D8(player));
            temp_v0 = func_0049B3D8(player);
            player += 1;
            func_00505C90(temp_v0);
        } while (player < *hero_count_ptr);
    }
    gui_context_select(4);
    func_00501498(func_0049B378());
    func_00505C90(func_0049B378());
    gui_context_select(saved_context);
}
