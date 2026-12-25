/* Not matching yet: BYTES 917/1364 (282 words differ) (tools/try_func.py func_L00_0060DD68 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf7 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    u8 *anchor;
    u8 *next;
    s16 a18, a1A, collision, flags;
} Vars;

typedef struct {
    u8 f0;
    u8 blend;
    u8 texture;
    u8 render;
    u32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern vu0_q D_0022C9C0[];
extern vu0_q D_0023EB70[];
extern vu0_q D_0023EB80[];
extern s32 func_004420A0(vu0_q *, f32, s32, s32);
extern vu0_q func_004FE0E0(vu0_q, vu0_q);
extern f32 func_004539F0(f32, f32);
extern void func_00490AC8(Particle *);

static __inline__ void resize(vu0_q *out, vu0_q v, vu0_q weight, f32 length) {
    vu0_q r, product, sum, scale;
    vu0_q saved[2];
    s32 bits;

    r = vu0_copy(v);
    scale = vu0_move_x(length);
    product = vu0_square(r);
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "m"(saved[1]));
    __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2" : "=r"(bits) : "j"(scale), "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq");
        r = vu0_copy(v);
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(r));
        *out = r;
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r) : "0"(r));
        *out = r;
    }
}

static __inline__ vu0_q transform(vu0_q v, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    __asm__("vmulax.xyzw ACC, %1, %0x\n\tvmadday.xyzw ACC, %2, %0y\n\tvmaddaz.xyzw ACC, %3, %0z\n\tvmaddw.xyzw %0, %4, %0w"
            : "+j"(v) : "j"(x), "j"(y), "j"(z), "j"(w));
    return v;
}

static __inline__ f32 length_of(vu0_q v) {
    vu0_q product, weight, sum, root;
    vu0_q saved[2];

    weight = vu0_ones();
    product = vu0_square(vu0_copy(v));
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "m"(saved[1]));
    __asm__("vsqrt Q, %0x" : : "j"(sum));
    saved[0] = sum;
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root));
    saved[1] = root;
    return vu0_read_x(root);
}

/* Updates one link of a particle chain: applies the pull of the links behind it, gravity and world collision, holds it
 * within reach of the link it hangs from and turns its sprite to face that link on screen. */
void func_L00_0060DD68(Particle *p) {
    vu0_q position;
    Vars *vars = &p->vars;
    Vars *link_vars;
    u8 *link;
    f32 distance, damping;
    s32 alpha;
    vu0_q pull;

    if (vars->flags != 255) {
        if ((*(u8 *)&vars->flags ^ 1) & 1) {
            link_vars = 0;
            link = vars->next;
            pull = vu0_zero();
            distance = 2.0f;
            damping = 0.15f;
            if (link) link_vars = (Vars *)(link + 0x20);
            if (!vars->collision) {
                while (link && !(*(u64 *)((u8 *)link_vars + 0x18) & 0x1FFFF00000000ULL)) {
                    position = vu0_sub_xyz(*(vu0_q *)(link + 0x10), p->position);
                    resize(&position, position, vu0_ones(), 0.2f / (distance * distance));
                    distance += 1.0f;
                    damping *= 0.999f;
                    pull = vu0_add_xyz(pull, position);
                    link = link_vars->next;
                    if (link) link_vars = (Vars *)(link + 0x20);
                }
            }
            damping = (0.15f - damping) + 1.07f;
            if (!link_vars || !link_vars->collision) vars->velocity = vu0_add_xyz(vars->velocity, pull);
            else vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F000000));
            if (vars->next) vars->velocity = vu0_scale_xyz(vars->velocity, vu0_float_x(damping));
            else vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F7851EC));
            vars->velocity = vu0_sub_z(vars->velocity, vu0_const_x(0x3CA3D70A));
            position = vu0_add_xyz(p->position, vars->velocity);
        } else {
            position = p->position;
        }
        if (vars->anchor) {
            pull = vu0_sub_xyz(position, *(vu0_q *)(vars->anchor + 0x10));
            if (__builtin_fabsf(length_of(pull) - 0.15f) > 0.1f) {
                resize(&pull, pull, vu0_ones(), 0.15f);
                position = vu0_add_xyz(pull, *(vu0_q *)(vars->anchor + 0x10));
            }
            if (func_004420A0(&position, 0.15f, 0, 0)) {
                if (!vars->collision) position = D_0023EB70[0];
                else position = p->position;
                vars->collision = 1;
            } else {
                vars->collision = 0;
            }
            if (vars->collision) {
                vars->velocity = func_004FE0E0(vars->velocity, D_0023EB80[0]);
                vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F733333));
            } else {
                vars->velocity = vu0_add_xyz(vars->velocity, vu0_sub_xyz(position, p->position));
                vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F000000));
            }
            vars->velocity = vu0_add_xyz(vars->velocity, vu0_sub_xyz(position, p->position));
            vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F000000));
        }
        p->position = position;
        if (*(u16 *)&vars->flags & 2) {
            alpha = (p->color >> 24) - 2;
            if (alpha > 0) {
                p->color = (p->color & 0xFFFFFF) | (alpha << 24);
            } else if (!vars->next) {
                if (vars->anchor) *(s32 *)(vars->anchor + 0x34) = 0;
                func_00490AC8(p);
                return;
            }
        }
    }
    if (vars->anchor) {
        vu0_q *camera = D_0022C9C0;
        vu0_q *matrix = camera - 8;
        vu0_q a, b;
        f32 angle;

        a = vu0_sub_xyz(*(vu0_q *)(vars->anchor + 0x10), camera[0]);
        a = transform(a, matrix[0], matrix[1], matrix[2], matrix[3]);
        b = vu0_sub_xyz(p->position, camera[0]);
        b = transform(b, matrix[0], matrix[1], matrix[2], matrix[3]);
        a = vu0_scale_xyz(a, vu0_float_x(1.0f / vec_w(a)));
        b = vu0_scale_xyz(b, vu0_float_x(1.0f / vec_w(b)));
        a = vu0_sub_xyz(a, b);
        angle = func_004539F0(vec_x(a), vec_y(a));
        p->angle = (s32)(angle * 128.0f / 3.1415927f) - 32;
    }
}
