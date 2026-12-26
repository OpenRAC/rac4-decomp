/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void moby_joint_world_matrix_pal(s32, s32, u8 *);

/* Returns the direction the bot aims in: a row of its own matrix with weapon 1, else the reverse
   of an axis of its gun's joint 0. */
vu0_q squad_bot_get_aim_direction(u8 *moby) {
    u8 joint_matrix[0x40] __attribute__((aligned(16)));
    u8 *vars;

    vars = *(u8 **)(moby + 0xAC);
    if (*(u8 *)(vars + 0x674) == 1) {
        return *(vu0_q *)(moby + 0xE0);
    }
    moby_joint_world_matrix_pal(*(s32 *)(vars + 0x6C8), 0, joint_matrix);
    return vu0_neg_xyz(*(vu0_q *)(joint_matrix + 0x10));
}
