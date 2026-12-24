/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
typedef struct {
    u8 pad0[0xC0];
    vu0_q rows[3];
} Target;

typedef struct {
    u8 pad0[8];
    Target *target;
    u8 padC[4];
    f32 f10;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    s32 f0;
    u32 f4;
    u32 f8;
    f32 fC;
    f32 f10;
} Params;

extern Params D_003A98F0;
extern s32 D_00222B28[1];
extern s32 D_0021DDB8[1];
extern vu0_q func_L01_00474688(void *);
extern f32 func_004756D0(f32, f32, f32);
extern s32 func_00453C68(s32, s32, f32);
extern void func_L00_005B8420(void *, vu0_q *, void *, s32, f32);

static __inline__ vu0_q add_w(vu0_q v, vu0_q x) {
    __asm__("vaddx.w %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ void scaled_frame(vu0_q *out, const vu0_q *rows, f32 scale) {
    vu0_q factor;

    out[0] = rows[0];
    out[1] = rows[1];
    out[2] = rows[2];
    vu0_store_unit(&out[3]);
    factor = vu0_float_x(scale);
    out[0] = vu0_scale_xyz(out[0], factor);
    out[1] = vu0_scale_xyz(out[1], factor);
    out[2] = vu0_scale_xyz(out[2], factor);
}

/* Draw the moby's ring effect with the target's axes. */
void func_L01_00474820(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q matrix[4];
    vu0_q pos;
    f32 t;

    if (vars == 0 || vars->target == 0) {
        return;
    }
    pos = func_L01_00474688(vars->target);
    t = vars->f10;
    pos = add_w(pos, vu0_float_x((1.0f - t) * 1.5f));
    D_003A98F0.fC = func_004756D0(0.0f, 0.1f, t);
    D_003A98F0.f10 = func_004756D0(0.0f, 0.4f, t);
    D_003A98F0.f4 = func_00453C68(0xFFD0A0, 0x20FFD0A0, t);
    D_003A98F0.f8 = func_00453C68(0xFFD0A0, 0xA0FFD0A0, t);
    scaled_frame(matrix, vars->target->rows, vec_w(pos));
    matrix[3] = pos;
    func_L00_005B8420(D_00222B28, matrix, &D_003A98F0, 0, (f32)(((s32)moby + D_0021DDB8[0]) % 60) / 60.0f);
}
