/* Not matching yet: BYTES 17/216 (9 words differ) (tools/try_func.py func_L05_004D66C0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

extern f32 D_003ADE78[][2];
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);

static __inline__ vu0_q add_x(vu0_q v, f32 x) {
    __asm__("vaddx.x %0, %0, %1x" : "+j"(v) : "j"(vu0_scalar(*(s32 *)&x)));
    return v;
}
static __inline__ vu0_q add_y(vu0_q v, f32 y) {
    __asm__("vaddx.y %0, %0, %1x" : "+j"(v) : "j"(vu0_scalar(*(s32 *)&y)));
    return v;
}

/* Writes the four corners of a quad around the object's position, scaled and turned by angle. */
void func_L05_004D66C0(u8 *a0, vu0_q *a1, f32 scale, f32 angle) {
    f32 c = func_00453928(angle);
    f32 s = func_00453940(angle);
    s32 i;

    for (i = 0; i < 4; i++) {
        f32 x = D_003ADE78[i][0];
        f32 y = D_003ADE78[i][1];
        {
            vu0_q p = *(vu0_q *)(a0 + 0x20);
            f32 dx = (x * c - y * s) * scale;
            f32 dy = (y * c + x * s) * scale;
            *a1 = p;
            *a1 = p = add_x(p, dx);
            *a1 = add_y(p, dy);
        }
        a1++;
    }
}
