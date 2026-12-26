/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    f32 x, y, z, w;
} Vec4;

typedef struct {
    s32 *alive;
    f32 angle;
    f32 limit;
    s32 color;
    vu0_q center;
} Vars;

typedef struct {
    u8 type;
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

extern vu0_q camera_position_l00_menu[];
extern s32 timer_tick_short(s16 *);
extern f32 math_sin(f32);
extern f32 angle_add(f32, f32);
extern void particle_free(Particle *);
extern u32 particle_color_mix(u32, u32, f32);

/* v scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q vu0_resize_weighted(vu0_q v, vu0_q weight, f32 length) {
    vu0_q r, product, sum, scale;
    vu0_q saved[2];
    s32 bits, word;

    word = vu0_word(length);
    product = vu0_square(v);
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "m"(saved[1]));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); __asm__("vrsqrt Q, %0x, %1x" : : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2 %0, %1" : "=r"(bits) : "j"(sum));
    r = vu0_copy(v);
    if (bits) {
        __asm__("vwaitq");
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(r));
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

/* A glint that turns about a point, set a little from it towards the camera, and shows only while it faces past its
 * limit. Frees itself when its owner's flag goes to zero or its life ends out of sight. */
void particle_update_orbit_glint(Particle *p) {
    Vars *vars = &p->vars;
    vu0_q offset, pull;
    vu0_q weight;
    f32 length;
    f32 facing;

    offset = vu0_sub_xyz(camera_position_l00_menu[0], vars->center);
    length = vu0_length(offset);
    weight = vu0_ones();
    if (length > 1.0f) {
        pull = vu0_resize_weighted(offset, weight, 0.25f);
    } else {
        pull = vu0_scale_xyz(offset, vu0_scalar(0x3E800000));
    }
    p->position = vu0_add_xyz(vars->center, pull);
    vars->angle = angle_add(vars->angle, ((Vec4 *)&vars->center)->w);
    facing = math_sin(vars->angle);
    if (timer_tick_short(&p->life)) {
        if (facing < vars->limit || facing < -0.9f) {
            goto kill;
        }
    }
    if (*vars->alive == 0) {
kill:
        *vars->alive = 0;
        particle_free(p);
        return;
    }
    if (vars->limit < facing) {
        f32 t = (facing - vars->limit) /
            (1.0f - vars->limit);

        p->color = particle_color_mix(0, vars->color, t);
    } else {
        p->color = 0;
    }
}
