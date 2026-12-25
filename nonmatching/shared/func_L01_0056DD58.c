/* Not matching yet: BYTES 31/260 (14 words differ) (tools/try_func.py func_L01_0056DD58 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

#define turn(v, m, acc)                                                        \
    __extension__({                                                            \
        vu0_q r_;                                                              \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"((m)[0]), "j"(v)); \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"((m)[1]), "j"(v)); \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"((m)[2]), "j"(v)); \
        __asm__("vmaddw.xyzw %0, $vf0, %2w" : "=j"(r_) : "l"(acc), "j"(v));    \
        r_;                                                                    \
    })

#define turn_self(v, m, acc)                                                        \
    __extension__({                                                            \
        vu0_q r_;                                                              \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"((m)[0]), "j"(v)); \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"((m)[1]), "j"(v)); \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"((m)[2]), "j"(v)); \
        __asm__("vmaddw.xyzw %0, $vf0, %0w" : "=j"(r_) : "0"(v), "l"(acc));    \
        r_;                                                                    \
    })

static __inline__ void put_z(f32 *z, vu0_q v) {
    if (z) {
        *z = vec_z(vu0_to_quad(v));
    }
}

/* The box of a matrix: the corner of its three axes and the one opposite, written where a place is given. */
void func_L01_0056DD58(const vu0_q *m, f32 *x0, f32 *x1, f32 *y0, f32 *y1, f32 *z0, f32 *z1) {
    s32 acc;
    vu0_q high = (vu0_pack(vu0_pair_const(0x3F800000, 0x3F800000), vu0_pair_const(0x3F800000, 0x3F800000)));
    vu0_q low = (vu0_pack(vu0_pair_const(0xBF800000, 0xBF800000), vu0_pair_const(0xBF800000, 0x3F800000)));
    vu0_q high_xy, low_xy, low_z, high_z, top, bottom, move;

    if (m) {
        top = vu0_add_xyz(turn(high, m, acc), m[3]);
        high_xy = vu0_to_quad(top);
        bottom = vu0_add_xyz(turn(low, m, acc), m[3]);
        low_xy = vu0_to_quad(bottom);
        if (x0) {
            *x0 = vec_x(bottom);
        }
        if (x1) {
            *x1 = vec_x(top);
        }
        if (y0) {
            *y0 = vec_y(bottom);
        }
        if (y1) {
            *y1 = vec_y(top);
        }
        if (z0) {
            *z0 = vec_z(bottom);
        }
        if (z1) {
            *z1 = vec_z(top);
        }
    }
}
