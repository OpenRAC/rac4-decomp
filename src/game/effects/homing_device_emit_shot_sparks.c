/* cflags: @divpad -G16 -fno-gcse -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[4];
    void *f4;
} Ride;

typedef struct {
    u8 pad0[0x270];
    vu0_q down;
    u8 pad280[0x25CC - 0x280];
    s32 state;
    u8 pad25D0[0x2F28 - 0x25D0];
    Ride *net_player;
} Hero;

typedef struct {
    u8 f;
} Flag;

typedef struct {
    vu0_q velocity;
    u8 pad10[4];
    s16 age_frames;
    u8 owner_index;
} HomingShotVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    HomingShotVars *pvars;
} Moby;

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 blend_mode;
    u8 pad4[0x20 - 4];
    vu0_q f20;
} Particle;

typedef struct {
    u8 pad0[0x5C];
    u8 *f5C;
    u8 pad60[0xD4 - 0x60];
    u8 *fD4;
} ParticleTextureLists;

extern ParticleTextureLists particle_texture_lists;

extern Hero *hero_get_by_index(s32);
extern Hero *local_hero_get(s32);
extern s32 random_next_int(void);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern vu0_q vector_random_in_box(f32);
extern Particle *particle_spawn_fading_ember(vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern Particle *particle_spawn_falling_spark(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, s32);

/* The length of v. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* Whether a pointer is set. */
static __inline__ s32 is_set(void *p) {
    return p != 0;
}

/* Whether the hero rides something. */
static __inline__ s32 is_riding(Hero *hero) {
    Flag r;

    r.f = 0;
    if (hero != 0 && hero->state != 0x9B && hero->net_player != 0) {
        r.f = is_set(hero->net_player->f4);
    }
    return r.f;
}

/* Adds to a vector's height. */
static __inline__ void raise(vu0_q *v, vu0_q amount) {
    *v = vu0_add_z(*v, amount);
}

/* How a particle of this strength is blended. */
static __inline__ u8 look_of(s32 alpha) {
    if (alpha == 0x40) {
        return 0x48;
    }
    return 0x44;
}

/* v with a length; a zero vector stays zero. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];
    s32 acc, q;
    vu0_q sum = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    vu0_q r = v;
    vu0_q out;

    saved[0] = sum;
    if (vu0_resize_test(length, sum, q)) {
        vu0_resize_product(out, r, q);
    } else {
        out = vu0_clear_xyz(v);
    }
    return out;
}

/* Emits the sparks of a flying shot: embers every 0.1 units between its old place and its new one and, for its first second,
 * now and then a puff of fire. */
void homing_device_emit_shot_sparks(Moby *moby, vu0_q current_pos, vu0_q previous_pos) {
    HomingShotVars *vars = moby->pvars;
    vu0_q from, to, place, step;
    Hero *hero;
    f32 travelled;
    s32 steps, i;
    Particle *particle;

    to = current_pos;
    from = previous_pos;
    hero = hero_get_by_index(vars->owner_index);
    if (!is_riding(hero)) {
        hero = local_hero_get(0);
    }
    travelled = length_of(vars->velocity);
    steps = travelled / 0.1f;
    place = from;
    step = resized(vu0_sub_xyz(to, from), travelled / steps);
    for (i = 0; i < steps; i++) {
        vu0_q drift;
        Particle *spark;
        f32 speed;
        s32 spin, life, alpha, colour;

        spin = rand_range_signed(1.0f, 3.0f);
        speed = rand_range(0.1f, 0.2f) * 0.016666668f;
        drift = vu0_scale_xyz(hero->down, vu0_float_x(-speed));
        life = rand_int(3, 6);
        if (random_next_int() & 2) {
            alpha = 0x40;
            colour = 0xFF7F40;
        } else {
            alpha = 0x60;
            colour = 0xFF4040;
        }
        spark = particle_spawn_fading_ember(&place, &drift, life, alpha, colour, spin, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        place = vu0_add_xyz(place, step);
        if (spark != 0) {
            spark->texture = particle_texture_lists.f5C[0];
            spark->blend_mode = look_of(alpha);
        }
    }
    if (vars->age_frames < 60) {
        if (rand_below(2)) {
            vu0_q velocity, jitter;
            s32 colour;

            velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0xBD088889));
            jitter = vector_random_in_box(0.10000001f);
            velocity = vu0_add_xyz(velocity, jitter);
            raise(&velocity, vu0_const_x(0x3D4CCCCE));
            colour = 0x7F80DFFF;
            if (rand_below(2)) {
                colour = 0x7F407FFF;
            }
            particle = particle_spawn_falling_spark(&moby->position, &velocity, colour, 0xFF, rand_int(10, 20), 0, -1, -1, 94500.0f, 0);
            if (particle != 0) {
                particle->f20 = vu0_set_w(particle->f20, vu0_w_bits(0x3ADA740E));
                particle->texture = particle_texture_lists.fD4[0];
            }
        }
    }
}
