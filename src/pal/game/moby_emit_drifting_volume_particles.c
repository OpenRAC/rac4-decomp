/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

/* A ball, or with a radius at the second point the space between two points. */
typedef struct {
    vu0_q from;
    vu0_q to;
} Volume;

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 kind;
} Particle;

typedef struct {
    u8 pad0[0x1A0];
    u8 *f1A0;
} Textures;

extern Textures particle_texture_lists;
extern s32 D_00222010[2];

extern s32 moby_collect_volumes(void *, s32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern s32 func_004757A0__pal(void *, s32, void *, s32, f32);
extern Particle *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);

/* The vector with w = 1. */
static __inline__ vu0_q with_w_one(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* Sets w of a point to 1. */
static __inline__ void set_w_one(vu0_q *v) {
    *v = with_w_one(*v);
}

/* A vector moved by another. */
static __inline__ vu0_q moved(vu0_q v, const vu0_q *offset) {
    return vu0_add_xyz(v, *offset);
}

/* A random direction with a length. */
static __inline__ vu0_q direction(f32 length) {
    f32 yaw = rand_angle_pal();
    f32 pitch = rand_angle_pal();

    return vector_from_angles_pal(D_00222010, length, yaw, pitch);
}

/* A colour with the bits of an alpha value. */
static __inline__ u32 with_alpha(u32 alpha, u32 color) {
    return color | alpha;
}

/* A particle of the spray, with one of four textures. */
static __inline__ void emit(vu0_q pos, vu0_q speed, s32 life, s32 delay, u32 color, u32 fade, f32 size, f32 end, f32 turn,
                            s32 texture) {
    Particle *particle = particle_spawn_size_color_blend(&pos, &speed, life, delay, color, fade, size, end, turn, texture);

    if (particle != 0) {
        particle->kind = 0x48;
        particle->texture = particle_texture_lists.f1A0[texture];
    }
}

/* Lets particles out of a moby's volumes, one from each, or else from up to eight points inside it; each only by a
 * chance, with a small speed of its own on top of the one given. */
void moby_emit_drifting_volume_particles(s32 unused, void *moby, vu0_q drift, s32 mask, s32 color, s32 low, s32 high, f32 chance) {
    vu0_q points[8];
    vu0_q speed;
    vu0_q pos;
    s32 count = moby_collect_volumes(moby, 0);

    if (count != 0) {
        Volume *volume = (Volume *)0x70000000;
        s32 i;

        for (i = 0; i < count; i++, volume++) {
            if (chance >= 1.0f || rand_range_pal(0.0f, 1.0f) < chance) {
                if (vec_w(volume->to) == 0.0f) {
                    vu0_q offset;

                    pos = volume->from;
                    set_w_one(&pos);
                    vector_random_speed_pal(&offset, 0.0f, vec_w(volume->from));
                    pos = vu0_add_xyz(pos, offset);
                } else {
                    vu0_q to = with_w_one(volume->to);
                    vu0_q from = volume->from;
                    f32 x, y, z, spread, t;

                    t = rand_range_pal(0.0f, 1.0f);
                    spread = ((f32 *)&volume->from)[3] * 0.4f;
                    pos = vu0_lerp_xyz(with_w_one(from), to, vu0_float_x(t));
                    x = rand_range_pal(-spread, spread);
                    y = rand_range_pal(-spread, spread);
                    z = rand_range_pal(-spread, spread);
                    pos = vu0_add_xyz(pos, vu0_join(vu0_xy_mixed(x, y), vu0_z_float_q(z)));
                }
                speed = moved(direction(0.008f), &drift);
                speed = vu0_add_z_lit(speed, 0.008f);
                emit(pos, speed, (rand_int_pal(low, high) * 5 + 2) / 6, rand_below_pal(10), with_alpha(0x7F000000, color & 0xFFFFFF), color & 0xFFFFFF,
                     63000.00390625f, 105000.0f, 0.0f, rand_below_pal(4));
            }
        }
    } else {
        s32 k;
        s32 i;

        for (k = 7; k != -1; k--) {
        }
        count = func_004757A0__pal(moby, 8, points, mask, 6.0f);
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if (chance >= 1.0f || rand_range_pal(0.0f, 1.0f) < chance) {
                    speed = moved(direction(0.008f), &drift);
                    speed = vu0_add_z_lit(speed, 0.008f);
                    emit(points[i], speed, (rand_int_pal(low, high) * 5 + 2) / 6, rand_below_pal(10), with_alpha(0x7F000000, color & 0xFFFFFF), color & 0xFFFFFF,
                     42000.0f, 84000.0f, 0.0f, rand_below_pal(4));
                }
            }
        }
    }
}
