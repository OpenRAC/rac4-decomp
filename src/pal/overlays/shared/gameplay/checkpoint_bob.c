/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Type2 {
    u8 pad0[0x8];
    f32 f8;
} Type2;

typedef struct BobObject {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Type2 *pvars;
    u8 padB0[0x48];
    f32 bob_angle;
} BobObject;

extern f32 angle_add_pal(f32 angle, f32 step);
extern f32 math_cos(f32);

/* Advances the angle at fF8 by 0.12566371 and sets the z of f10 to fAC->f8 + 3 + 0.5 * `math_cos`(angle). */
void checkpoint_bob(BobObject *o) {
    Type2 *s = o->pvars;
    vu0_q v;
    vu0_q zv;
    f32 z;

    o->bob_angle = angle_add_pal(o->bob_angle, 0.12566371f);
    z = s->f8 + 3.0f + math_cos(o->bob_angle) * 0.5f;
    v = o->position;
    /* qmtc2 takes a 64-bit GPR: widen the bits of z to 64 bits. */
    __asm__("qmtc2.ni %2, %1\n\tvaddx.z %0, $vf0, %1x"
            : "+j"(v), "=&j"(zv)
            : "r"((s64)*(s32 *)&z));
    o->position = v;
}
