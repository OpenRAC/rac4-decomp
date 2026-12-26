/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad00[0xD0];
    Moby *feet[1];
    u8 padD4[0x270 - 0xD4];
    vu0_q points[1];
} Walker;

typedef struct {
    u8 pad00[2];
    u8 sprite;
} Particle;

typedef struct {
    u8 pad00[0x5C];
    u8 *f5C;
} ParticleTextureTable;

extern s32 func_004F86B8(void);
extern void water_ripple_spawn(vu0_q *, s32, s32, f32, f32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_gray_speck(vu0_q *, vu0_q *, s32, s32);
extern u32 color_mix(u32, u32, f32);
extern Particle *particle_spawn_falling_flame(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern ParticleTextureTable particle_texture_table;

static __inline__ vu0_q at_angle(f32 angle, f32 length) {
    f32 pair[2];
    vu0_q lanes;
    s32 vf15;

    lanes = vu0_call_c60(angle, vf15);
    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0));
}

static __inline__ void set_level(vu0_q *v, f32 angle, f32 length) {
    *v = vu0_set_xyz(*v, at_angle(angle, length));
}

static __inline__ void set_rise(vu0_q *v, u32 word) {
    *v = vu0_set_z(*v, vu0_const_x(word));
}

static __inline__ vu0_q sum_of(const vu0_q *v, vu0_q by) {
    return vu0_add_xyz(*v, by);
}

static __inline__ void move_x(vu0_q *v, f32 x) {
    *v = vu0_add_x(*v, vu0_float_x(x));
}

static __inline__ void move_y(vu0_q *v, f32 y) {
    *v = vu0_add_y(*v, vu0_float_x(y));
}

static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* A ring of rising smoke: how many puffs, how fast they spread and rise, their two colours, and the ranges of their
 * strength and life. */
#define puffs(count, spread, rise, dark, light, thin, thick, shortest, longest, size, grow, fade)       \
    for (i = 0; i < (count); i++) {                                                                      \
        Particle *puff;                                                                                  \
        s32 color, alpha, life;                                                                          \
                                                                                                         \
        set_level(&drift, func_00472690(), spread);                                                      \
        set_rise(&drift, rise);                                                                          \
        color = func_00453C68(dark, light, func_004725D8(0.0f, 1.0f));                                   \
        alpha = func_00472590(thin, thick);                                                              \
        life = func_00472590(shortest, longest);                                                         \
        puff = func_00493888(&point, &drift, life, color, func_00472560(3), alpha, 0, 0, size, grow, fade); \
        if (puff != 0) {                                                                                 \
            puff->sprite = *D_00298958.f5C;                                                              \
        }                                                                                                \
    }

/* Shows a foot of a walker coming down: on hard steps a shock and a ring of debris, then smoke in the colours of the
 * ground of the level. */
void walker_foot_land_effects(void *unused, Walker *walker, s32 foot, s32 kind) {
    vu0_q point = *(foot + walker->points);
    vu0_q drift;
    s32 hard = 0;
    s32 ground;
    s32 i;

    if (kind == 0 || kind == 14 || kind == 13) {
        hard = 1;
    }
    if (kind == 1) {
        hard = 1;
    }
    ground = func_004F86B8();
    if (hard) {
        vu0_q at;
        f32 z = vec_z(point);

        if (kind == 14) {
            z += 0.2f;
        }
        at = point;
        at = vu0_set_z(at, vu0_float_x(z));
        water_ripple_spawn(&at, 4, 0, 1.5f, 1.05f);
    }
    if (hard || ground == 3) {
        vu0_q away, step, move;
        s32 acc;
        f32 z;
        s32 count;

        away = vu0_sub_xyz(point, walker->feet[foot]->position);
        away = vu0_set_z(away, vu0_const_x(0));
        move = vu0_resize_own(away, 0.033333335f);
        step = move;
        z = vu0_lane_z(point);
        if (kind == 14) {
            z += 0.2f;
        }
        count = 8;
        if (hard) {
            count = 16;
        }
        for (i = 0; i < count; i++) {
            f32 pair[2];
            s32 vf15;
            f32 sine, cosine, out, up;
            vu0_q lanes, velocity, start;

            lanes = vu0_call_c60(rand_angle(), vf15);
            pair[0] = vec_x(lanes);
            pair[1] = vec_x(__builtin_prot3w(lanes));
            sine = pair[0];
            cosine = pair[1];
            if (hard) {
                out = rand_range(0.0f, 0.050000004f);
                up = rand_range(0.050000004f, 0.13333334f);
            } else {
                out = rand_range(0.0f, 0.033333335f);
                up = rand_range(0.016666668f, 0.10000001f);
            }
            velocity = vu0_join(vu0_xy_mixed(cosine * out, sine * out), vu0_z_float_q(up));
            start = point;
            move = sum_of(&velocity, step);
            velocity = move;
            move_x(&start, vec_x(move) * 8.0f);
            move_y(&start, vec_y(move) * 8.0f);
            if (hard) {
                set_z(&start, z - rand_range(0.0f, 0.2f));
            }
            {
                s32 which = rand_below(2);

                particle_spawn_gray_speck(&start, &velocity, which, rand_int(0x5A, 0x78));
            }
        }
    }
    switch (ground) {
    case 1:
        puffs(10, 0.025000002f, 0x3C088889, 0x303840, 0x283038, 0x30, 0x40, 0x28, 0x3C, 105000.0f, 210000.0f, 0.00055555557f)
        break;
    case 2:
        puffs(15, 0.041666668f, 0x3C4CCCCE, 0x383028, 0x302820, 0x28, 0x40, 0x28, 0x32, 52500.0f, 105000.0f, 0.0033333334f)
        break;
    case 3:
        puffs(10, 0.033333335f, 0x3C4CCCCE, 0x383028, 0x302018, 0x18, 0x28, 0x1E, 0x32, 105000.0f, 210000.0f, 0.0022222223f)
        break;
    default:
        puffs(15, 0.050000004f, 0x3B888889, 0x303030, 0x282828, 0x20, 0x30, 0x14, 0x19, 52500.0f, 105000.0f, 0.0011111111f)
        break;
    }
}
