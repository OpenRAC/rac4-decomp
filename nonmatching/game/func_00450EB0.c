/* Not matching yet: BYTES 123/276 (52 words differ) (tools/try_func.py func_00450EB0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

#define vu0_turn4_row(v, x, y, z, w, acc)                                                 \
    __extension__({                                                                      \
        vu0_q r_;                                                                        \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v));                \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v));     \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v));     \
        __asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "l"(acc), "j"(w), "j"(v));        \
        r_;                                                                              \
    })

typedef struct {
    f32 u, v;
} Spot;

extern vu0_q *D_00221270;
extern s32 *D_00221274;
extern Spot *D_00221278;
extern f32 D_003D0340[];
extern f32 D_003D0370[];

static __inline__ vu0_q make(u64 zw) {
    return vu0_pack(vu0_pair_const(0, 0), zw);
}

static __inline__ vu0_q turn(vu0_q v, vu0_q x, vu0_q y, vu0_q z, const vu0_q *w) {
    s32 acc;

    return vu0_turn4_row(v, x, y, z, *w, acc);
}

static __inline__ vu0_q turn2(vu0_q v, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    s32 acc;

    return vu0_turn4_row(v, x, y, z, w, acc);
}

static __inline__ vu0_q flat(f32 x, f32 y) {
    u64 xy = vu0_pair_floats(x, y);

    return vu0_pack(xy, vu0_pair_const(0, 0));
}

static __inline__ vu0_q zw(f32 z, f32 w) {
    return vu0_pack(vu0_pair_const(0, 0), vu0_pair_floats(z, w));
}

static __inline__ void set_flat(vu0_q *v, f32 x, f32 y) {
    *v = vu0_set_xy(*v, vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0)));
}

/* Fills every second point of a strip with the next corner of a ring, turned by a matrix, with its color and one step less of the height. */
void func_00450EB0(s32 i, const vu0_q *m, s32 end, f32 *height, s32 color, f32 size, f32 z) {
    vu0_q p[1];
    vu0_q v;
    s32 k;

    *height -= 1.0f;
    v = vu0_pack(vu0_pair_const(0, 0), vu0_pair_floats(z, 1.0f));
    for (k = 0; i < end; i += 2, k++) {
        v = vu0_set_xy(v, vu0_pack(vu0_pair_floats(size * D_003D0340[k], size * D_003D0370[k]), vu0_pair_const(0, 0)));
        p[0] = vu0_turn4(v, m);
        D_00221270[i] = p[0]; D_00221274[i] = color; D_00221278[i].v = *height;
    }
}
