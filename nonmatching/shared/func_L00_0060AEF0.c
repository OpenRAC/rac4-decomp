/* Not matching yet: SIZE ours 788 / disc 784 (tools/try_func.py func_L00_0060AEF0 --diff). Not part of the build. */
/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf5 */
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
f32 D_0021ECD0 = 0.0f;
f32 D_0021ECD4 = 0.0f;
f32 D_0021ECC4 = 0.0f;
f32 D_0021ECC0 = 0.0f;
f32 D_0021ECA4 = 0.0f;
f32 D_0021ECA0 = 0.0f;
extern void func_00475AD0(f32 *, f32 *, f32, f32, f32, f32);
extern s32 func_00453C68(s32, s32, f32);
extern s32 func_00453508(s16 *);
extern void func_00490AC8(Type2 *);
static __inline__ vu0_q resize2(vu0_q v, f32 length) {
    vu0_q out, r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits;

    weight = vu0_ones();
    scale = vu0_move_x(length);
    r = vu0_copy(v);
    product = vu0_square(r);
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "m"(saved[1]));
    __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2" : "=r"(bits) : "j"(scale), "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq");
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v));
    }
    return out;
}

static __inline__ vu0_q ones2(void) {
    vu0_q v;
    __asm__("vmaxw.xyzw %0,$vf0,$vf0w" : "=j"(v));
    return v;
}
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q root;
    root = vu0_sqrt_x(&saved[0], vu0_sum_xyz(vu0_square(v), ones2()));
    saved[1] = root;
    return vu0_read_x(root);
}

/* Moves and slows the particle, shifts its height, blends size and colour over its life, fades the end and frees it. */
void func_L00_0060AEF0(Type2 *p) {
    Type1 *vars = &p->f20;
    f32 drag;
    f32 remaining;
    f32 scale;
    s32 bad;
    vu0_q pos;
    vu0_q vel;

    p->position = vu0_add_xyz(p->position, vars->velocity);
    p->f8 += vars->f1E;
    drag = -length(vars->velocity);
    scale = 1.0f;
    func_00475AD0(&vars->f10, &drag, 0.0f, 0.0f, D_0021ECD0 * 0.00027777778f, drag);
    vars->velocity = resize2(vars->velocity, -drag);
    remaining = (f32)p->fA / (f32)vars->f1D;
    p->position = vu0_add_z(p->position, vu0_float_x(D_0021ECD4 * 0.016666668f));
    if (vars->f1F & 1) {
        f32 end = D_0021ECC0;
        f32 start = D_0021ECC4 * scale;
        p->fC = ((end - start) * remaining + start) * 210000.0f;
    } else {
        f32 end = D_0021ECA0;
        f32 start = D_0021ECA4 * scale;
        p->fC = ((end - start) * remaining + start) * 210000.0f;
    }
    p->f4 = func_00453C68(vars->f18, vars->f14, remaining);
    if (p->fA < 15) {
        p->f4 = func_00453C68(p->f4 & 0xFFFFFF, p->f4, p->fA / 10.0f);
    }
    bad = 0;
    pos = p->position;
    if (vec_x(pos) < 2.0f || vec_x(pos) > 1021.0f || vec_y(pos) < 2.0f || vec_y(pos) > 1021.0f ||
        vec_z(pos) < 2.0f || vec_z(pos) > 1021.0f || func_00453508(&p->fA)) {
        bad = 1;
    }
    if ((u8)bad) {
        func_00490AC8(p);
    } else if (vars->f10 < 0.01f) {
        p->fA--;
    }
}
