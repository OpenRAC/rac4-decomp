/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x2EF0];
    void *f2EF0;
} Player;

extern f32 D_00248380[];
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);
extern f32 func_004539F0(f32, f32);
extern void func_L00_005E3688(void *, vu0_q *);
extern Player *func_L00_006A9190(s32);

static __inline__ vu0_q copy_xyz(vu0_q d, vu0_q s) {
    __asm__("vmove.xyz %0, %1" : "+j"(d) : "j"(s));
    return d;
}

/* Points the flat shadow offset along the direction of the first player's part, or straight down without one. */
void func_L00_005DE380(void) {
    vu0_q v;
    f32 angle;
    Player *p = func_L00_006A9190(0);

    if (p != 0 && p->f2EF0 != 0) {
        func_L00_005E3688(p->f2EF0, &v);
    } else {
        v = copy_xyz(v, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0xBF7D70A4, 0)));
    }
    angle = func_004539F0(((f32 *)&v)[0], ((f32 *)&v)[1]);
    D_00248380[0] = func_00453928(angle) * 0.14f;
    D_00248380[1] = func_00453940(angle) * 0.14f;
    D_00248380[2] = -0.99f;
}
