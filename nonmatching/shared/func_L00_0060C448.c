/* Not matching yet: SIZE ours 672 / disc 660 (tools/try_func.py func_L00_0060C448 --diff). Not part of the build. */
/* cflags: @divpad -O2 -G8 -fopt-stack -fno-gcse -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    s32 colorStart;
    s32 colorEnd;
    s16 lifeStart;
    s16 sheds;
    f32 size;
} Vars;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 pad8[2];
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern s32 D_0021DDB8;
extern s32 func_00453508(s16 *);
extern void func_00490AC8(Particle *);
extern s32 func_L00_005E8EE8(s32, s32, f32);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);
extern void *func_00492150(vu0_q *, vu0_q *, s32, s32, s32, s32, f32);

static __inline__ f32 sqrt_len(vu0_q *saved, vu0_q *second, vu0_q sum) {
    vu0_q root;
    __asm__("vsqrt Q, %1x\n\tsqc2 %1, %0" : "=m"(*saved) : "j"(sum));
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root));
    *second = root;
    return vu0_read_x(root);
}

/* Shrinks a trailing spark and fades its colour, moves it under gravity, and either sheds a smaller spark on odd
 * frames or damps its velocity. */
void func_L00_0060C448(Particle *p) {
    vu0_q saved;
    vu0_q random[1];
    vu0_q length;
    Vars *vars = &p->vars;
    f32 inverse;

    if (func_00453508(&p->life)) {
        func_00490AC8(p);
        return;
    }
    inverse = 1.0f / vars->lifeStart;
    p->size = p->life * vars->size * inverse;
    p->color = func_L00_005E8EE8(vars->colorEnd, vars->colorStart, p->life * inverse);
    {
        vu0_q position = vu0_add_xyz(p->position, vars->velocity);
        vu0_q velocity = vu0_sub_z(vars->velocity, vu0_const_x(0x3A83126F));
        p->position = position;
        vars->velocity = velocity;
    }
    if (vars->sheds && (D_0021DDB8 & 1)) {
        f32 x, y, z, len;
        x = func_004725D8(-1.0f, 1.0f);
        y = func_004725D8(-1.0f, 1.0f);
        z = func_004725D8(-1.0f, 1.0f);
        random[0] = vu0_pack(vu0_pair(vu0_bits(x), vu0_bits(y)), vu0_pair(vu0_bits(z), 0));
        {
        vu0_q v = vars->velocity;
        len = sqrt_len(&saved, &length, vu0_dot_xyz(v, v));
        }
        random[0] = vu0_resize(random[0], len * func_004725D8(0.21f, 0.25f));
        random[0] = vu0_add_xyz(random[0], vars->velocity);
        random[0] = vu0_scale_xyz(random[0], vu0_float_x(func_004725D8(0.75f, 0.95f)));
        func_00492150(&p->position, random, p->color, vars->colorEnd, func_00472590(15, 20), 0, p->size);
    } else {
        vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F75C28F));
    }
}
