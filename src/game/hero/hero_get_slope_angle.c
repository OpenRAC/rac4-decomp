/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x60];
    vu0_q f60[4];
    u8 padA0[0x2659 - 0xA0];
    u8 gravity_mode;
} Hero;

extern f32 math_atan2(f32, f32);

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

static __inline__ f32 slope(vu0_q v) {
    return math_atan2(vec_z(v), length_xy(v));
}

/* The slope of a direction, taken in the hero's own frame while the frame is tilted. */
f32 hero_get_slope_angle(Hero *hero, vu0_q *direction) {
    switch (hero->gravity_mode) {
        case 0:
            return slope(*direction);
        case 1:
        case 2:
            return slope(turned(*direction, hero->f60));
    }
    return 0.0f;
}
