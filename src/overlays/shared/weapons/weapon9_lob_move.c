/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern f32 lob_gravity_l01;
extern void projectile_offset_down(u8 *, u8 *, f32);
extern s32 coll_test_line(u8 *, u8 *, s32, u8 *, s32);

/* Moves a projectile by its velocity, applies gravity to the velocity and sets state 8 when the
   path from the old position hits something. */
void weapon9_lob_move(u8 *moby) {
    u8 previous[0x10] __attribute__((aligned(16)));
    u8 *position;
    vu0_q old_position;
    u8 *velocity;
    s32 hit;

    position = (moby + 0x10);
    old_position = *(vu0_q *)(moby + 0x10);
    velocity = *(u8 **)(moby + 0xAC);
    *(vu0_q *)(previous) = old_position;
    *(vu0_q *)(moby + 0x10) = vu0_add_xyz(old_position, *(vu0_q *)(velocity));
    projectile_offset_down(position, velocity, ((lob_gravity_l01 * 0.00027777778f) * 0.100000001f));
    hit = coll_test_line(previous, position, 0x1000, moby, 0);
    if (hit != 0) {
        *(u8 *)(moby + 0x20) = 8;
    }
}
