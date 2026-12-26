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

/* v with one lane scaled. */
static __inline__ vu0_q scale_z(vu0_q v, vu0_q s) {
    __asm__("vmulx.z %0, %0, %1x" : "+j"(v) : "j"(s));
    return v;
}

/* Scales the height of a point, in the hero's own axes when a mode is on. */
void hero_scale_point_height(Hero *hero, vu0_q *out, vu0_q *in, f32 z) {
    vu0_q p[1];

    switch (hero->mode) {
    case 0:
        *out = *in;
        *out = scale_z(*out, vu0_float_x(z));
        break;
    case 1:
    case 2:
        p[0] = vu0_turn4(*in, hero->down);
        *out = p[0];
        *out = scale_z(*out, vu0_float_x(z));
        p[0] = vu0_turn4(*out, hero->up);
        *out = p[0];
        break;
    }
}
