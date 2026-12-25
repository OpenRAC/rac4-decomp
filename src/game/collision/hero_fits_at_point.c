/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x204];
    f32 f204;
    u8 pad208[0x2CE8];
    void *f2EF0;
} Type1;

extern s32 func_004420A0(vu0_q *, f32, s32, void *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);

/* Whether a hero fits at a place: nothing in the way there, and ground below along the given direction. */
s32 hero_fits_at_point(vu0_q place, vu0_q up, Type1 *hero) {
    s32 fits = 1;

    if (func_004420A0(&place, hero->f204, 0x24, hero->f2EF0)) {
        fits = 0;
    } else {
        vu0_q from = place;
        vu0_q to = place;

        from = vu0_add_xyz(from, vu0_scale_xyz(up, vu0_const_x(0x40000000)));
        to = vu0_add_xyz(to, vu0_scale_xyz(up, vu0_const_x(0xC1F00000)));
        if (coll_test_line(&from, &to, 0x1022, hero->f2EF0, 0) == 0) {
            fits = 0;
        }
    }
    return fits;
}
