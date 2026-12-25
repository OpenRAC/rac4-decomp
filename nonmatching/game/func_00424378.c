/* Not matching yet: BYTES 186/276 (63 words differ) (tools/try_func.py func_00424378 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf4 -mno-split-addresses */
#include "common.h"
#include "vu0.h"

typedef int u128 __attribute__((mode(TI)));

extern f32 D_003D0340[];
extern f32 D_003D0370[];
extern vu0_q D_0021E670[];
extern s32 D_00221288;
extern void func_00452698(s32 *, u8 *, s32, vu0_q *);

static __inline__ vu0_q set_x(vu0_q v, vu0_q x) {
    __asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q set_y(vu0_q v, vu0_q y) {
    __asm__("vaddx.y %0, $vf0, %1x" : "+j"(v) : "j"(y));
    return v;
}

/* Places eleven points around the object, scaled by two tables, and writes each into the slot table. */
void func_00424378(u8 *moby, f32 t) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    vu0_q pos;
    vu0_q add = *(vu0_q *)(vars + 0x40);
    s32 i;

    for (i = 0; i < 11; i++) {
        vu0_q v = D_0021E670[0];
        vu0_q *m = (vu0_q *)(moby + 0xC0);
        vu0_q ax = m[0];
        vu0_q az = m[2];
        v = set_x(v, vu0_move_x(t * D_003D0340[i]));
        v = set_y(v, vu0_float_x(t * D_003D0370[i]));
        pos = vu0_rotate_resident(v, ax, m[1], az);
        pos = vu0_add_xyz(pos, add);
        func_00452698(&D_00221288, vars + 0x80, i, &pos);
    }
}
