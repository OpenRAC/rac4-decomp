/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Type2 {
    u8 pad0[0x598];
    f32 base_height;
    u8 pad59C[0x58];
    f32 height_offset;
    u8 pad5F8[0x4];
    f32 size;
} Type2;

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Type2 *vars;
} Type1;

extern f32 math_lerp_cosine(f32 start, f32 end, f32 t);

/* Sets the drone's height to its base height at vars+0x598 plus an offset blended by t between
   -4 and -1.5 times its size. */
void hover_drone_set_rise_height(Type1 *moby, f32 t) {
    Type2 *vars = moby->vars;
    vu0_q v;
    vu0_q z_vector;
    f32 z;

    vars->height_offset = math_lerp_cosine(vars->size * -4.0f, vars->size * -1.5f, t);
    z = vars->base_height + vars->height_offset;
    v = moby->position;
    /* qmtc2 takes a 64-bit GPR: widen the bits of z to 64 bits. */
    __asm__("qmtc2.ni %2, %1\n\tvaddx.z %0, $vf0, %1x"
            : "+j"(v), "=&j"(z_vector)
            : "r"((s64)*(s32 *)&z));
    moby->position = v;
}
