/* Not matching yet: SIZE ours 196 / disc 204 (tools/try_func.py func_00524E70 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q up[4];
    vu0_q down[4];
    u8 padA0[0x25B9];
    u8 mode;
} Hero;

/* v with one lane scaled. */
static __inline__ vu0_q scale_x(vu0_q v, vu0_q s) {
    __asm__("vmulx.x %0, %0, %1x" : "+j"(v) : "j"(s));
    return v;
}

/* v with one lane scaled. */
static __inline__ vu0_q scale_y(vu0_q v, vu0_q s) {
    __asm__("vmulx.y %0, %0, %1x" : "+j"(v) : "j"(s));
    return v;
}

/* Scales the ground lanes of a point, in the hero's own axes when a mode is on. */
void func_00524E70(Hero *hero, vu0_q *out, vu0_q *in, f32 scale) {
    vu0_q p[1];

    switch (hero->mode) {
    case 0:
        *out = scale_x(*out, vu0_float_x(scale));
        *out = scale_y(*out, vu0_float_x(scale));
        break;
    case 1:
    case 2:
        p[0] = vu0_turn4(*in, hero->down);
        *out = p[0];
        *out = scale_x(*out, vu0_float_x(scale));
        *out = scale_y(*out, vu0_float_x(scale));
        p[0] = vu0_turn4(*out, hero->up);
        *out = p[0];
        break;
    }
}
