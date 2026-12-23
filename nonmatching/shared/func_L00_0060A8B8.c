/* Not matching yet: BYTES 76/1588 (27 words differ) (tools/try_func.py func_L00_0060A8B8 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf5 @divpad -Wa,-mips4 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} Vec4;

typedef struct {
    vu0_q velocity;
    s32 color;
    s32 end_color;
    u8 spin;
    u8 flags;
    u8 generation;
    u8 duration;
    f32 end_size;
} Vars;

typedef struct {
    u8 f0;
    u8 blend;
    u8 texture;
    u8 render;
    s32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern f32 D_002222C8;
extern vu0_q D_0022C9C0[];
extern s32 func_00453508(s16 *);
extern s32 func_00453568(void *);
extern s32 func_00453C68(s32, s32, f32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_00490AC8(Particle *);
extern Particle *func_00491CC0(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32);

/* *src scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q vu0_resize_at(vu0_q *src, f32 length) {
    vu0_q v, r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits;

    weight = vu0_ones();
    scale = vu0_move_x(length);
    v = *src;
    r = vu0_copy(v);
    product = vu0_square(r);
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "m"(saved[1]));
    __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2" : "=r"(bits) : "j"(scale), "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq");
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r) : "0"(r));
    }
    return r;
}

/* The length of v. */
static __inline__ f32 vu0_length(vu0_q v) {
    vu0_q product, weight, sum, root;
    vu0_q saved[2];

    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(weight));
    __asm__("vmul.xyzw %0, %1, %1" : "=j"(product) : "j"(v));
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "m"(saved[1]));
    __asm__("vsqrt Q, %0x" : : "j"(sum));
    saved[0] = sum;
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root));
    saved[1] = root;
    return vu0_read_x(root);
}

/* sqrt.s without the compiler's test for a NaN. */
static __inline__ f32 sqrt_asm(f32 x) {
    f32 r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* A ball of fire: it slows down as it moves, grows to its size and goes from one colour to another; most of the way
 * through its life it throws five smaller ones off. At its end it turns once into smoke, or into a last puff that
 * rises and fades. */
void func_L00_0060A8B8(Particle *p) {
    Vars *vars = &p->vars;
    s32 i;

    p->angle++;
    if ((vars->flags ^ 1) & 1) {
        p->position = vu0_add_xyz(p->position, p->vars.velocity);
        if (vars->flags & 4) {
            p->vars.velocity = vu0_add_z(p->vars.velocity, vu0_const_x(0x3B326750));
        }
        {
            f32 drag = (vars->flags & 2) ? 0.6f : 0.8f;
            p->vars.velocity = vu0_scale_xyz(p->vars.velocity, vu0_float_x(drag));
        }
        if (p->life == (s32)(vars->duration * 0.85f) && vars->generation < 2 && !(vars->flags & 4)) {
            vu0_q *position = &p->position;

            for (i = 4; i >= 0; i--) {
                s32 life = vars->duration * func_004725D8(0.9f, 1.1f);
                f32 speed = ((Vec4 *)&vars->velocity)->w;
                s32 spin = vars->spin;
                f32 scale = func_004725D8(0.85f, 1.0f);

                func_00491CC0(position, &vars->velocity, vars->color, vars->end_color, life, spin, vars->generation + 1, vars->flags, vars->end_size, speed * scale);
            }
        }
        if (!(vars->flags & 4)) {
            f32 size = vars->end_size;
            f32 duration = vars->duration;
            f32 a, b, age, root, low, high, distance;

            b = (duration * 8.0f - duration * 3.0f * size) / ((size * 8.0f) * size + size * 8.0f);
            a = (duration * 3.0f + b * 8.0f * size) / (size * -8.0f);
            age = duration - p->life;
            root = sqrt_asm(b * b - a * 4.0f * age);
            high = -b + root;
            low = -b - root;
            low /= a + a;
            high /= a + a;
            if (low < high) {
                p->size = high;
            } else {
                p->size = low;
            }
            distance = vu0_length(vu0_sub_xyz(p->position, D_0022C9C0[0]));
            if (distance < 10.0f) {
                p->size *= distance * 0.075f + 0.25f;
            }
        }
        if (vars->flags & 2) {
            p->color = func_00453C68(vars->color, 0xFFFFFFF, (f32)p->life / (f32)vars->duration);
        } else {
            p->color = func_00453C68(vars->end_color, vars->color, (f32)p->life / (f32)vars->duration);
        }
        func_00453568(&vars->spin);
        if (func_00453508(&p->life)) {
            if (vars->flags & 2) {
                s32 duration = vars->duration * 3;
                f32 speed;

                p->life = duration;
                vars->duration = duration;
                speed = ((Vec4 *)&vars->velocity)->w;
                vars->flags = (vars->flags & ~2) | 4;
                vars->velocity = vu0_resize_at(&vars->velocity, speed * func_004725D8(1.6f, 2.0f));
            } else {
                s32 life;

                vars->color = vars->end_color;
                vars->end_color = p->render == 0x48 ? 0 : 0x0F2F3F3F;
                vars->flags |= 1;
                life = func_00472590(vars->duration * 2, vars->duration * 3);
                if (vars->flags & 8) {
                    life *= 5;
                }
                vars->duration = life;
                p->life = (u8)life;
            }
        }
    } else {
        s32 second = (s32)(vars->duration * 0.75f) + 1;
        s32 first = (s32)(vars->duration * 0.25f) + 1;

        p->vars.velocity = vu0_add_z(p->vars.velocity, vu0_const_x(0x3A5A740E));
        p->position = vu0_add_xyz(p->position, p->vars.velocity);
        p->vars.velocity = vu0_scale_xyz(p->vars.velocity, vu0_const_x(0x3F7AE148));
        if (second < p->life) {
            p->color = func_00453C68(vars->end_color, vars->color, (f32)(p->life - second) / (f32)first);
        } else if (p->render == 0x48) {
            p->life = 0;
        } else {
            p->color = (p->color & 0xFFFFFF) | ((p->life * 15 / second) << 24);
        }
        if (D_002222C8 > 1.0f) {
            func_00453508(&p->life);
        }
        if (func_00453508(&p->life)) {
            func_00490AC8(p);
        }
    }
}
