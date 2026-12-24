/* Not matching yet: BYTES 39/200 (tools/try_func.py func_0044DDA0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

#define lp64(lo, hi)                                            \
    __extension__ ({                                                      \
        u64 pair_;                                                     \
        s32 hi_, lo_;                                                    \
        __asm__("lw %1, %3\n\tlw %2, %4\n\tpextlw %0, %1, %2"            \
                : "=r"(pair_), "=&r"(hi_), "=&r"(lo_) : "m"(hi), "m"(lo)); \
        pair_;                                                           \
    })

typedef struct {
    f32 x, y;
} Vec2;

/* Scales a list of 2D points about a centre. */
void func_0044DDA0(void *unused, f32 scale_x, f32 scale_y, Vec2 centre, s32 count, Vec2 *points) {
    u64 xy = vu0_pair_floats(scale_x, scale_y);
    u64 zero = vu0_pair_const(0, 0);
    u64 last = vu0_pair_const(0, 0x3F800000);
    vu0_q origin = vu0_pack(vu0_pair(*(s32 *)&centre.x, vu0_word(centre.y)), last);
    vu0_q point = vu0_pack(zero, last);
    vu0_q scale = vu0_pack(xy, zero);
    vu0_q out;
    s32 i;

    for (i = 0; i < count; i++) {
        vu0_q raw = vu0_pack(lp64(points[i].x, points[i].y), vu0_pair_const(0, 0));
        __asm__("vmove.xy %0, %1" : "+j"(point) : "j"(raw));
        out = vu0_sub_xyz(point, origin);
        __asm__("vmul.xyz %0, %0, %1" : "+j"(out) : "j"(vu0_from_quad(scale)));
        out = vu0_add_xyz(out, origin);
        points[i] = *(Vec2 *)&out;
    }
}
