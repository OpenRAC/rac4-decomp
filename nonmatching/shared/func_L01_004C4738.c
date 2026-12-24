/* Not matching yet: BYTES 142/476 (tools/try_func.py func_L01_004C4738 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x114];
    f32 f114;
    u8 pad118[0x20];
    s32 f138;
    u8 pad13C[0xD4];
    vu0_q velocity;
    u8 pad220[0x84];
    s32 f2A4;
    u8 pad2A8[0xC];
    u8 f2B4;
    u8 pad2B5[0x1F];
    f32 f2D4;
    f32 f2D8;
    u8 pad2DC[0x14];
    f32 f2F0;
    f32 f2F4;
    s32 f2F8;
    u16 f2FC;
    u16 pad2FE;
    u16 table[16];
    void *f320;
    u8 pad324[0x18];
    s32 f33C;
    u8 pad340[0x120];
    u8 f460;
    u8 f461;
} Vars;

typedef struct {
    u8 pad0[0x10];
    u128 position;
    u8 pad20[0x14];
    u16 f34;
    u8 pad36[0x3E];
    u16 f74;
    u8 pad76[0x36];
    Vars *vars;
    u8 padB0[0x10];
    u128 fC0;
    u8 padD0[0x20];
    u128 fF0;
} Moby;

extern s32 D_0021DDB8;
extern void func_L01_004C4560(Moby *);
extern s32 func_L01_005AC9D0(Moby *, s32);
extern f32 func_004539F0(f32, f32);
extern void func_L01_0056D620(void *, Moby *);
extern void func_L01_0056D280(Moby *, s32, void *, void *, void *);
extern void func_00473A88(Moby *, s32, s32);

static __inline__ void load_angle(f32 angle) {
    __asm__("qmtc2.ni %0, $vf15" : : "r"(angle) : "vf15");
}

static __inline__ vu0_q run_sin_cos(void) {
    vu0_q sc;
    __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(sc) : : "vf15");
    return sc;
}

/* Copies the object's state from the source into it, aims its velocity along the source's facing and sets state 1. */
void func_L01_004C4738(Moby *moby, s32 arg1, Moby *src) {
    Vars *vars;
    Vars *srcVars;
    s32 i;

    srcVars = src->vars;
    moby->position = src->position;
    vars = moby->vars;
    moby->fF0 = src->fF0;
    moby->f34 |= src->f34 & 0x8000;
    vars->f138 = srcVars->f138;
    vars->f114 = srcVars->f114;
    vars->f33C = 3;
    vars->f461 = 0;
    vars->f460 = 0;
    moby->f74 = 0;
    func_L01_004C4560(moby);
    if (func_L01_005AC9D0(moby, 3)) {
        f32 angle = func_004539F0(vec_x(src->fC0), vec_y(src->fC0));
        u64 zz;
        vu0_q sc;
        vu0_q v;
        f32 x, y;
        f32 dir[2];
        zz = vu0_xy_zero();
        load_angle(angle);
        sc = run_sin_cos();
        x = vec_x(sc);
        y = vec_y(sc);
        dir[0] = x;
        dir[1] = y;
        {
            vu0_q w = vars->velocity;
            __asm__("vmove.xyz %0, %1" : "+j"(w) : "j"(vu0_pack(vu0_pair(vu0_bits(y * -0.016666668f), vu0_bits(x * -0.016666668f)), zz)));
            vars->velocity = w;
            w = vu0_set_z(w, vu0_const_x(0x3ADA740F));
            vars->velocity = w;
        }
        vars->f2F0 = 5.0f;
        vars->f2F4 = 7.0f;
        vars->f2D8 = 0.00083333335f;
        vars->f2D4 = 0.00083333335f;
        vars->f2F8 = 0;
        vars->f2B4 = 0;
        vars->f2A4 = D_0021DDB8;
    }
    vars->f2FC = srcVars->f2FC;
    for (i = 0; i < 16; i++) {
        vars->table[i] = srcVars->table[i];
    }
    func_L01_0056D620((u8 *)srcVars->f320 + 0xD0, moby);
    func_L01_0056D280(moby, 0, 0, 0, srcVars->f320);
    func_00473A88(moby, 1, -1);
}
