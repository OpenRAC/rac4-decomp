/* cflags: @divpad -mvu0-use-vf0-vf14 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/core.h"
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
    s32 color;
} Particle;

typedef struct {
    u8 pad0[0x14];
    f32 f14;
} Health;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xE0 - 0x20];
    vu0_q up;
} Moby;

extern u8 *particle_texture_lists[];

extern s32 random_next_int(void);
extern s32 moby_collect_volumes(void *, s32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern s32 func_004757A0__pal(void *, s32, void *, s32, f32);
extern Health *moby_get_damage_vars_pal(Moby *);
extern Particle *particle_spawn_falling_flame(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* The vector with w = 1. */
static __inline__ vu0_q with_w_one(vu0_q v) {
    return vu0_set_w(v, vu0_unit_r());
}

/* Sets w of a point to 1. */
static __inline__ void set_w_one(vu0_q *v) {
    *v = with_w_one(*v);
}

/* Length of a vector. */
static __inline__ vu0_q length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved);
}

/* Scales *v, whose squared length is sum, to a length; a zero vector stays zero.
 * FAKEMATCH: every call here passes 1.0f, so the test leaves no code; its 1.0f lets loop.c take the 1.0f of the chance test
 * out of the loop, as on the disc. */
static __inline__ void set_length(vu0_q *v, vu0_q sum, f32 length) {
    if (length == 1.0f) {
        vu0_normalize_sum(v, sum);
    } else {
        *v = vu0_resize(*v, length);
    }
}

/* The x of a sum, which is stored too. */
static __inline__ f32 saved_x(vu0_q sum) {
    vu0_q saved[1];

    saved[0] = sum;
    return vu0_read_x(saved[0]);
}

/* Adds to the height of a vector in memory. */
static __inline__ void raise(vu0_q *v, f32 z) {
    *v = vu0_add_z(*v, vu0_float_x(z));
}

/* A flame, or smoke where it grows; which texture and tint it has depends on the kind of fire. */
static __inline__ void emit(vu0_q pos, const vu0_q *drift, s32 life, f32 size, f32 end, s32 kind, s32 tint) {
    vu0_q speed = *drift;
    Particle *particle;
    s32 alpha;
    f32 turn;

    if (end < size) {
        alpha = 0x7F;
        turn = rand_range_pal(15.0f, 25.0f) * 0.00040000002f;
        raise(&speed, rand_range_pal(1.0f, 6.0f) * 0.020000001f);
    } else {
        alpha = 0x40;
        turn = rand_range_pal(-4.0f, -10.0f) * 0.00040000002f;
    }
    particle = particle_spawn_falling_flame(&pos, &speed, (life * 5 + 2) / 6, 0x808080, rand_int_pal(-2, 4), alpha, 0, 0, size * 3.0f * 210000.0f, end * 3.0f * 210000.0f, turn);
    if (particle != 0) {
        switch (kind) {
        case 0:
            if (tint != 0) {
                particle->color = tint;
                particle->texture = particle_texture_lists[0x61][3];
                particle->kind = rand_below_pal(4) ? 0x44 : 0x48;
            } else if (rand_below_pal(3)) {
                particle->color = 0x7F407FFF;
                particle->texture = particle_texture_lists[0x61][3];
                particle->kind = rand_below_pal(4) ? 0x44 : 0x48;
            } else {
                particle->texture = particle_texture_lists[0x5B][4];
                particle->kind = 0x48;
            }
            break;
        case 1:
            particle->color = tint;
            particle->texture = particle_texture_lists[0x61][3];
            break;
        case 2:
            particle->texture = particle_texture_lists[0x5B][4];
            particle->kind = 0x48;
            break;
        }
    }
}

/* Lets a moby burn: flames and smoke out of its volumes, or else from up to eight points inside it, each only by a chance. */
void moby_emit_burn_effects(s32 unused, Moby *moby, vu0_q drift, s32 mask, s32 tint, f32 chance, s32 kind) {
    vu0_q points[8];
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
                    vu0_q from, to;
                    f32 x, y, z, spread, t;

                    to = volume->to;
                    set_w_one(&to);
                    from = volume->from;

                    t = rand_range_pal(0.0f, 1.0f);
                    spread = vu0_lane_w(volume->from) * 0.4f;
                    from = with_w_one(from);
                    pos = vu0_lerp_xyz(from, to, vu0_float_x(t));
                    x = rand_range_pal(-spread, spread);
                    y = rand_range_pal(-spread, spread);
                    z = rand_range_pal(-spread, spread);
                    pos = vu0_add_xyz(pos, vu0_join(vu0_xy_mixed(x, y), vu0_z_float_q(z)));
                }
                if (random_next_int() & 4) {
                    emit(pos, &drift, rand_int_pal(10, 20), vu0_lane_w(volume->from) * 0.8f, vu0_lane_w(volume->from) * 0.2f, kind, tint);
                } else {
                    emit(pos, &drift, rand_int_pal(10, 20), vu0_lane_w(volume->from) * 0.9f, vu0_lane_w(volume->from) * 2.0f, kind, tint);
                }
            }
        }
    } else {
        Health *health = moby_get_damage_vars_pal(moby);
        s32 number;
        s32 k;
        s32 i;

        if (health != 0 && health->f14 > 5.0f) {
            return;
        }
        for (k = 7; k != -1; k--) { /* the count over the eight points stays, with nothing to do */
        }
        number = func_004757A0__pal(moby, 8, points, mask, 6.0f);
        if (number != 0) {
            for (i = 0; i < number; i++) {
                if (chance >= 1.0f || rand_range_pal(0.0f, 1.0f) < chance) {
                    vu0_q away, unit;
                    s32 acc;

                    away = vu0_sub_xyz(*(points + i), moby->position);
                    length_of(away);
                    away = vu0_scale_xyz(away, vu0_lit_x(0.8f));
                    *(points + i) = vu0_add_xyz(away, moby->position);
                    unit = away;
                    set_length(&unit, vu0_sum_acc(vu0_mul(unit, unit), vu0_ones(), acc), 1.0f);
                    {
                        f32 rise = saved_x(vu0_sum_after(vu0_mul(unit, moby->up), vu0_ones(), acc));
                        s32 extra = rise * rise * rise * rise * rise * rise * 20.0f;
                        s32 j;

                        for (j = 0; j < 1; j++) {
                            if (random_next_int() & 4) {
                                emit(*(points + i), &drift, rand_int_pal(10, 20) + extra, 0.2f, 0.1f, kind, tint);
                            } else {
                                emit(*(points + i), &drift, rand_int_pal(10, 20) + extra, 0.3f, 1.0f, kind, tint);
                            }
                    }
                    }
                }
            }
        }
    }
}
