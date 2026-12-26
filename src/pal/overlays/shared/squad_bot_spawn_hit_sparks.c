/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x6AE];
    s16 f6AE;
} Vars;

typedef struct {
    f32 x, y, z;
    u8 padC[0xA0];
    Vars *vars;
} Moby;

extern u8 draw_callbacks[4];
extern vu0_q D_L01_00221DA0;
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern void moby_set_tint(u8 *, s32, s32, void *);
extern void moby_get_random_surface_points(u8 *, vu0_q *, s32, s32);
extern void callback_list_append_pal(void *, void *, Moby *);
extern vu0_q squad_bot_get_muzzle_position(Moby *, s32);
extern void squad_bot_hit_glows_draw(Moby *);
extern s32 particle_spawn_type2(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

/* A number of 60 Hz frames in 50 Hz frames. */
static __inline__ s32 frames_50(s32 n) {
    return (n * 5 + 2) / 6;
}

/* The distance between two points; ones is (1, 1, 1, 1). */
static __inline__ f32 distance(vu0_q a, vu0_q b, vu0_q ones, vu0_q *saved) {
    a = vu0_sub_xyz(a, b);
    a = vu0_mul(a, a);
    return vu0_read_x(vu0_sqrt_in_slot(vu0_sum_slot_xyz(a, ones, saved), saved));
}

/* Sets the w lane of a vector in place. */
static __inline__ void set_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* vu0_resize_copy_in with the vector of ones given by the caller and the squared length stored before the root. */
static __inline__ vu0_q resize_by_open_in(vu0_q v, f32 length, vu0_q weight, vu0_q *saved) {
    vu0_q r, product, sum, scale;
    s32 bits, word, q;

    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));
    r = v;
    product = vu0_mul(r, r);
    sum = vu0_sum_lo_xyz(product, weight);
    saved[0] = sum;
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

/* Copies a vector by address. */
static __inline__ void set(vu0_q *to, const vu0_q *from) {
    *to = *from;
}

/* Lets an object burst into sixty sparks, or draws four sparks from it into the weapon and starts its next step. */
void squad_bot_spawn_hit_sparks(Moby *moby, u8 *object) {
    vu0_q points[60];
    vu0_q saved[2];
    Vars *vars = moby->vars;
    vu0_q center;
    vu0_q ones = vu0_ones();
    s32 i, j, n;

    for (n = 59; n != -1; n--) {
    }
    if (vars->f6AE == 1) {
        moby_set_tint(object, 1, 0x80808080, 0);
        {
            f32 x = moby->x;
            f32 y = moby->y;
            f32 z = moby->z;

            center = pcpyld_asm(vu0_z_float_q(z * 0.0009765625f), vu0_quad_xy(x * 0.0009765625f, y * 0.0009765625f));
        }
        moby_get_random_surface_points(object, points, 60, -1);
        for (i = 0; i < 60; i++) {
            vu0_q speed, drag;
            s32 delay = frames_50(rand_int_pal(1, 1));
            s32 life = frames_50(rand_int_pal(0x28, 0x50)) >> 1;
            s32 fade = frames_50(rand_int_pal(0x1E, 0x3C)) >> 1;
            f32 length = rand_range_pal(2.0f, 4.0f) * 0.020000001f;
            s32 color;
            vu0_q way = vu0_sub_xyz(points[i], center);

            speed = resize_by_open_in(way, length, ones, saved);
            set_w(&speed, vu0_w_bits(0x3DCCCCCD));
            drag = speed;
            set_w(&drag, vu0_w_bits(0x3E99999A));
            color = color_mix_pal(0x80800000, 0x80806060, rand_range_pal(0.0f, 1.0f));
            particle_spawn_type2(&points[i], &speed, &drag, color, color, delay, life, fade, 0x1003E);
        }
    } else {
        vu0_q target;

        moby_get_random_surface_points(object, points, 4, -1);
        target = squad_bot_get_muzzle_position(moby, 0);
        for (j = 0; j < 4; j++) {
            vu0_q speed, drag;
            s32 delay = frames_50(rand_int_pal(1, 1));
            s32 life = frames_50(rand_int_pal(0x28, 0x50));
            s32 fade = frames_50(rand_int_pal(0x1E, 0x3C));
            f32 length = distance(points[j], target, ones, saved);
            f32 inverse = 1.0f / length;
            f32 rate = length / (f32)(delay + (life >> 1) + 1);
            vu0_q slow;
            vu0_q way = vu0_sub_xyz(points[j], target);
            s32 color;

            way = vu0_scale_xyz(way, vu0_float_x(rate));
            way = vu0_scale_xyz(way, vu0_float_x(inverse));
            speed = way;
            set_w(&speed, vu0_w_bits(0x3DCCCCCD));
            drag = 0;
            set(&slow, &D_L01_00221DA0);
            slow = vu0_set_w(slow, vu0_w_bits(0x3E99999A));
            set(&drag, &slow);
            color = color_mix_pal(0x80800000, 0x80806060, rand_range_pal(0.0f, 1.0f));
            particle_spawn_type2(&target, &speed, &drag, color, color, delay, life, fade, 0x1003E);
        }
        callback_list_append_pal(draw_callbacks, squad_bot_hit_glows_draw, moby);
    }
}
