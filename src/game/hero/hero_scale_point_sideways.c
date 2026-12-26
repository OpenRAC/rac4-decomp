/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q up[4];
    vu0_q down[4];
    u8 padA0[0x25B9];
    u8 mode;
} Hero;

/* Scales a point sideways, in the hero's own axes when a mode is on. */
void hero_scale_point_sideways(Hero *hero, vu0_q *out, vu0_q *in, f32 scale) {
    vu0_q p[1];

    switch (hero->mode) {
    case 0:
        *out = vu0_scale_x(*out, vu0_float_here(scale));
        *out = vu0_scale_y(*out, vu0_float_here(scale));
        break;
    case 1:
    case 2:
        p[0] = vu0_turn4(*in, hero->down);
        *out = p[0];
        *out = vu0_scale_x(*out, vu0_float_here(scale));
        *out = vu0_scale_y(*out, vu0_float_here(scale));
        p[0] = vu0_turn4(*out, hero->up);
        *out = p[0];
        break;
    }
}
