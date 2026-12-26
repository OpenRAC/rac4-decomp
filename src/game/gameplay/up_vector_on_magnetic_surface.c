/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x2F8];
    s16 x2F8;
    u8 pad2FA[0x2EF0 - 0x2FA];
    u8 *moby;
} Hero;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, u8 *, s32);
extern s32 collision_hit_material(void);

/* Writes the up direction at a point: the hero's up while the magnetic surface is below, else straight up. */
void up_vector_on_magnetic_surface(Hero *hero, vu0_q *point, vu0_q *up) {
    vu0_q start;
    vu0_q end;

    if (hero != 0 && hero->x2F8 != 0) {
        *up = *(vu0_q *)(hero->moby + 0xE0);
        start = vu0_resize_at(up, 0.1f);
        start = vu0_add_xyz(start, *point);
        end = vu0_resize_at(up, -6.0f);
        end = vu0_add_xyz(end, *point);
        if (coll_test_line(&start, &end, 2, 0, 0) != 0 && collision_hit_material() == 2) {
            return;
        }
    }
    {
        vu0_q axis[1];

        axis[0] = vu0_rotated_axis();
        *up = axis[0];
    }
}
