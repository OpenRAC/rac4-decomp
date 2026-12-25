/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
typedef struct {
    vu0_q velocity;
    f32 f10;
    s32 f14;
    s32 f18;
    u8 f1C;
    u8 f1D;
    u8 f1E;
    u8 f1F;
} Type1;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 f8;
    u8 f9;
    s16 fA;
    f32 fC;
    vu0_q position;
    Type1 f20;
} Type2;
f32 D_L00_0021ED50 = 48.0f;
f32 D_L00_0021ED54 = 1.0f;
f32 D_L00_0021ED44 = 3.0f;
f32 D_L00_0021ED40 = 1.0f;
f32 D_L00_0021ED24 = 1.25f;
f32 D_L00_0021ED20 = 0.25f;
extern void func_004763B0(f32 *, f32 *, f32, f32, f32, f32);
extern s32 func_00454480(s32, s32, f32);
extern s32 func_00453D20(s16 *);
extern void func_004915B0(Type2 *);

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());

    return vu0_read_x(vu0_sqrt(sum, saved));
}

static __inline__ void set_length(vu0_q *v, f32 length) {
    *v = vu0_resize_at(v, length);
}

/* Moves and slows the particle, shifts its height, blends size and colour over its life, fades the end and frees it. */
void func_L00_0060DD68__pal(Type2 *p) {
    Type1 *vars = &p->f20;
    f32 drag;
    f32 remaining;
    f32 scale;
    s32 bad;
    vu0_q pos;

    scale = 1.0f;
    p->f8 += vars->f1E;
    p->position = vu0_add_xyz(p->position, vars->velocity);
    drag = -length(vars->velocity);
    func_004763B0(&vars->f10, &drag, 0.0f, 0.0f, D_L00_0021ED50 * 0.00040000002f, drag);
    set_length(&vars->velocity, -drag);
    p->position = vu0_add_z(p->position, vu0_float_x(D_L00_0021ED54 * 0.020000001f));
    remaining = (f32)p->fA / (f32)vars->f1D;
    if (vars->f1F & 1) {
        f32 end = D_L00_0021ED40;
        f32 start = D_L00_0021ED44 * scale;
        p->fC = ((end - start) * remaining + start) * 210000.0f;
    } else {
        f32 end = D_L00_0021ED20;
        f32 start = D_L00_0021ED24 * scale;
        p->fC = ((end - start) * remaining + start) * 210000.0f;
    }
    p->f4 = func_00454480(vars->f18, vars->f14, remaining);
    if (p->fA < 12) {
        p->f4 = func_00454480(p->f4 & 0xFFFFFF, p->f4, p->fA / 8.0f);
    }
    bad = 0;
    pos = p->position;
    if (vec_x(pos) < 2.0f || vec_x(pos) > 1021.0f || vec_y(pos) < 2.0f || vec_y(pos) > 1021.0f ||
        vec_z(pos) < 2.0f || vec_z(pos) > 1021.0f || func_00453D20(&p->fA)) {
        bad = 1;
    }
    if ((u8)bad) {
        func_004915B0(p);
    } else if (vars->f10 < 0.01f) {
        p->fA--;
    }
}
