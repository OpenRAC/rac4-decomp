/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x44];
    s32 f44;
    u8 pad48[4];
    f32 f4C;
} Type1;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Type1 *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
} Type2;

extern s32 D_00222B28;
extern s32 func_0047ED10(s32);
extern void func_L00_005B7820(s32 *, vu0_q *, s32, s32, s32, s32, f32);

static __inline__ void scale_axes(vu0_q *out, const vu0_q *axes, Type1 *vars) {
    out[0] = vu0_scale_xyz(axes[0], vu0_load_x(vars->f4C));
    out[1] = vu0_scale_xyz(axes[1], vu0_load_x(vars->f4C));
    out[2] = vu0_scale_xyz(axes[2], vu0_load_x(vars->f4C));
}

/* Draws the object's glow, its axes scaled by the current size. */
void func_L01_003EA180(Type2 *self) {
    Type1 *vars = self->fAC;
    vu0_q m[4];
    s32 color = 0x30102030;

    scale_axes(m, self->fC0, vars);
    m[3] = self->f10;
    if (vars->f44 == 2) {
        color = func_0047ED10(0x30);
    }
    func_L00_005B7820(&D_00222B28, m, 0xE, color, 0xF, 0, 0.0f);
}
