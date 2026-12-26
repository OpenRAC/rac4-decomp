#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void toggle_object_fast_start(u8 *);
void moby_set_state(u8 *, s32, s32);
void toggle_object_fast_move_parts(u8 *);

/* Runs a two-position object: it moves its progress by 0.03 a frame between 0 and 1 following a
   switch flag. */
void toggle_object_fast_update(u8 *moby) {
    u8 *vars;

    if (*(u8 *)(moby + 0x20) == 0) {
        toggle_object_fast_start(moby);
    }

    vars = *(u8 **)(moby + 0xAC);
    switch (*(u8 *)(moby + 0x20)) {
        case 1:
            if (*(u8 *)(vars + 0xC) == 0) {
                moby_set_state(moby, 2, -1);
            }
            break;
        case 2:
            if (*(u8 *)(vars + 0xC) == 1) {
                moby_set_state(moby, 4, -1);
            } else {
                *(f32 *)(vars + 8) += 0.03f;
                if (*(f32 *)(vars + 8) >= 1.0f) {
                    *(f32 *)(vars + 8) = 1.0f;
                    moby_set_state(moby, 3, -1);
                }
                toggle_object_fast_move_parts(moby);
            }
            break;
        case 3:
            if (*(u8 *)(vars + 0xC) == 1) {
                moby_set_state(moby, 4, -1);
            }
            break;
        case 4:
            if (*(u8 *)(vars + 0xC) == 0) {
                moby_set_state(moby, 2, -1);
            } else {
                *(f32 *)(vars + 8) -= 0.03f;
                if (*(f32 *)(vars + 8) <= 0.0f) {
                    *(f32 *)(vars + 8) = 0.0f;
                    moby_set_state(moby, 1, -1);
                }
                toggle_object_fast_move_parts(moby);
            }
            break;
    }
}
