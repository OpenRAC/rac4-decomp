#include "common.h"
#include "names/game.h"
s32 gui_context_current(void);
void *local_hero_get(s32);
/* Returns whether the given d-pad direction was newly pressed by the current player while no
   other direction is held. */
s32 dpad_direction_just_pressed(s32 button) {
    u8 *pad = *(u8 **)((u8 *)local_hero_get(gui_context_current()) + 0x2F00);
    s32 result = 0;
    if (~*(s32 *)(pad + 0x1BC) & *(s32 *)(pad + 0x1B0) & button) {
        s32 held_directions = *(s32 *)(pad + 0x1B4) & 0xF000;
        s32 other_directions = held_directions & ~button;
        result = other_directions == 0;
    }
    return result;
}
