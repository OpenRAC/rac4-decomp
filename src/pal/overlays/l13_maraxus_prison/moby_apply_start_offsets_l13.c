/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void moby_set_state(u8 *, u8, s32);

/* Saves the moby's position and rotation in its pvars. When the halfword at pvars +0x46 is set,
   adds the two offsets in the pvars to position and rotation and enters state 2; otherwise
   enters state 4. */
void moby_apply_start_offsets_l13(u8 *moby) {
    union { vu0_q q; f32 x; } turned;
    vu0_q position;
    u8 *vars;
    s16 use_offsets;
    vu0_q rotation;
    vu0_q position_offset;
    u8 marks;
    vu0_q rotation_offset;
    vu0_q saved_rotation;

    position = *(vu0_q *)(moby + 0x10);
    vars = *(u8 **)(moby + 0xAC);
    *(vu0_q *)(vars + 0x20) = position;
    use_offsets = *(s16 *)(vars + 0x46);
    rotation = *(vu0_q *)(moby + 0xF0);
    *(s32 *)(vars + 0x4C) = -1;
    *(vu0_q *)(vars + 0x30) = rotation;
    if (use_offsets != 0) {
        position_offset = *(vu0_q *)(vars);
        marks = *(u8 *)(moby + 0xBE);
        *(vu0_q *)(moby + 0x10) = vu0_add_xyz(position, position_offset);
        rotation_offset = *(vu0_q *)(vars + 0x10);
        saved_rotation = *(vu0_q *)(vars + 0x30);
        turned.q = vu0_add_xyz(saved_rotation, rotation_offset);
        *(u8 *)(moby + 0xBE) = (marks | 4);
        *(vu0_q *)(moby + 0xF0) = turned.q;
        moby_set_state(moby, 2, -1);
    } else {
        moby_set_state(moby, 4, -1);
    }
}
