/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x32 - 0x21];
    s16 f32_;
} Moby;

typedef struct Car {
    u8 pad0[0x170];
    struct Car *vehicle;
    u8 pad174[0x250 - 0x174];
    vu0_q velocity;
} Car;

typedef struct {
    u8 pad0[0x40];
    vu0_q normal;
    u8 pad50[0xA0 - 0x50];
    vu0_q point;
    f32 fraction;
    u8 padB4[0xB9 - 0xB4];
    u8 floor;
    u8 padBA[0xC0 - 0xBA];
} Wheel;

extern s32 D_002226A8;
extern Wheel hoverbike_ground_probes[];
extern s32 D_0039AEB8[];

extern s32 effect_sphere_is_visible(void *, const vu0_q *, f32, f32);
extern s32 func_004F9738(void);
extern f32 rand_angle_pal(void);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern u32 color_mix_pal(u32, u32, f32);
extern void particle_spawn_type2(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

typedef struct {
    vu0_q q;
} Vector;

/* The length of a vector in the x lane. */
static __inline__ vu0_q length(const vu0_q *v) {
    vu0_q saved[2];

    return vu0_sqrt(vu0_sum_lo_xyz(vu0_square(*v), vu0_ones()), saved);
}

/* The dot product of two vectors in the x lane; acc is the ACC that the call before it leaves. */
static __inline__ vu0_q dot(vu0_q a, vu0_q b, s32 acc) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_after(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return sum;
}

/* Makes a direction in the ground plane from the sine and cosine of an angle. */
static __inline__ void flat_direction(Vector *direction, vu0_q lanes) {
    f32 pair[2];

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    direction->q = vu0_set_xyz(direction->q, vu0_join(vu0_quad_floats_q(pair[1], pair[0]), vu0_pair_const(0, 0)));
}

static __inline__ void raise(Vector *v, vu0_q by) {
    v->q = vu0_add_z(v->q, by);
}

static __inline__ void move(Vector *v, vu0_q by) {
    v->q = vu0_add_xyz(v->q, by);
}

static __inline__ void scale(Vector *v, vu0_q by) {
    v->q = vu0_scale_xyz(v->q, by);
}

static __inline__ void set_w(Vector *v, vu0_q w) {
    v->q = vu0_set_w(v->q, w);
}

/* Throws up dust at each of the three ground probes that rest on the floor while the hoverbike
   is driven, thicker the faster it moves. velocity is read before it is set, as on the disc:
   only its w is left, and that is set at the end. */
void hoverbike_spawn_dust(Moby *moby, Car *vehicle) {
    Vector position;
    Vector velocity;
    Vector change;
    vu0_q drift;
    Wheel *wheel;
    f32 strength;
    s32 i;

    if (moby->state != 4 || D_0039AEB8[0] == 0) {
        return;
    }
    if (effect_sphere_is_visible(&D_002226A8, &moby->position, moby->f32_, 3.0f) == -1) {
        return;
    }
    vehicle = vehicle->vehicle;
    func_004F9738();
    drift = vu0_scale_here(vehicle->velocity, vu0_lit_x(0.5f));
    {
        f32 speed = vu0_read_x(length(&vehicle->velocity));
        f32 top = 0.48000002f;

        strength = speed / top;
    }
    strength = strength > 1.0f ? 1.0f : strength;
    strength = strength < 0.5f ? 0.5f : strength;
    wheel = hoverbike_ground_probes;
    for (i = 0; i < 3; i++, wheel++) {
        if (wheel->floor) {
            f32 load;
            f32 range;
            f32 down;
            f32 angle;
            f32 mix;
            vu0_q normal;
            vu0_q part;
            vu0_q step;
            u32 color;
            s32 vf15, acc;

            load = wheel->fraction - 0.4f;
            range = 0.6f;
            load /= range;
            load = load > 0.8f ? 0.8f : load;
            position.q = wheel->point;
            raise(&position, vu0_lit_x(0.15f));
            load = load < 0.0f ? 0.0f : load;
            angle = rand_angle_pal();
            flat_direction(&velocity, vu0_c60_acc(angle, vf15, acc));
            part = vu0_lit_x(0.2f);
            step = wheel->normal;
            step = vu0_scale_xyz(step, part);
            move(&velocity, step);
            scale(&velocity, vu0_lit_x(0.060000002f));
            normal = wheel->normal;
            down = vu0_read_x(dot(drift, normal, acc));
            move(&velocity, vu0_sub_xyz(drift, vu0_scale_xyz(normal, vu0_float_x(down))));
            move(&velocity, vu0_scale_xyz(normal, vu0_float_x(fabs_asm(down))));
            change.q = vu0_scale_xyz(velocity.q, part);
            load = 1.0f - load;
            mix = rand_range_pal(0.0f, 1.0f);
            load *= strength;
            color = color_mix_pal(0x8070787C, 0x6050585C, mix);
            color = color_mix_pal((color & 0xFFFFFF) | 0xF, color, load);
            set_w(&velocity, vu0_w_bits(0x3F000000));
            set_w(&change, vu0_w_bits(0x3F800000));
            particle_spawn_type2(&position.q, &velocity.q, &change.q, color, (color & 0xFFFFFF) | 0xF, 2, rand_int_pal(25, 33), 0,
                              -1);
        }
    }
}
