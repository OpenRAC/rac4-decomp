/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

/* The parts of a moby read here: its place and the object it belongs to. */
typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xB8 - 0x20];
    void *owner;
} Moby;

/* What a vehicle can be asked for. */
typedef struct {
    u8 pad00[0x40];
    vu0_q *(*velocity)(void *);
} VehicleOps;

/*
 * Where something that starts at from and moves by way each frame is after
 * 18 frames.
 */
static __inline__ vu0_q ahead(const vu0_q *from, const vu0_q *way) {
    return vu0_add_xyz(*from, vu0_scale_xyz(*way, vu0_const_x(0x41900000)));
}

/* The vehicle's own data: its joints, its wheel mobys and where the wheels are. */
typedef struct {
    u8 pad00[0x4C];
    VehicleOps *ops;
    u8 pad50[0x80 - 0x50];
    vu0_q joints[5];
    Moby *parts[4];
    u8 padE0[0x270 - 0xE0];
    vu0_q wheels[4];
    u8 pad2B0[0x2C4 - 0x2B0];
    s8 joint[4];
} Vars;

extern s32 game_frame_count;

extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void particle_spawn_gray_speck(vu0_q *, vu0_q *, s32, s32);
extern s32 particle_spawn_spinning_puff(vu0_q *, vu0_q *, s32, f32, f32);
extern vu0_q vector_random_in_range_xyz(f32, f32);

/* One frame of a second. */
#define FRAME 0.020000001f

/* Takes a vector off another one in place. */
static __inline__ void take_from(vu0_q *v, vu0_q by) {
    *v = vu0_sub_xyz(*v, by);
}

/* Puts a point at a height. */
static __inline__ void raise_to(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/*
 * A level vector along an angle: sc holds the angle's sine and cosine, radius
 * is its length.
 */
static __inline__ vu0_q flat(const f32 *sc, f32 radius) {
    return vu0_join(vu0_xy_floats(sc[1] * radius, sc[0] * radius), vu0_zw_const(0));
}

/*
 * Whether this frame is one of every count frames, for effects that do not
 * start on each frame.
 */
static __inline__ s32 every(s32 count) {
    return game_frame_count % count == 0;
}

/* Throws dust up behind a wheel that slides: two streaks beside its track, and now and then a loose puff. */
void walker_spawn_skid_dust(Moby *moby, Vars *vars, s32 wheel) {
    f32 sc[2];
    vu0_q speed, pos, start, drift, side;
    vu0_q *velocity;
    f32 height, heading, angle, size, x, y;
    s32 i;
    s32 vf15;
    s32 streak = 2;
    s32 puff = 3;

    velocity = vars->ops->velocity(moby->owner);
    height = vec_z(*(vars->wheels + wheel));
    height += 0.2f;
    if (every(streak)) {
        s32 joint = vars->joint[wheel];

        if (joint >= 0) {
            side = vu0_sub_xyz(*(vars->joints + joint), *(vars->wheels + wheel));
        } else {
            side = vu0_sub_xyz(*(vars->wheels + wheel), vars->parts[wheel]->position);
        }
        side = vu0_set_z(side, vu0_const_x(0));
        heading = math_atan2_pal(vec_x(side), vec_y(side));
        for (i = 0; i < 2; i++) {
            vu0_sin_cos(i == 0 ? angle_add_pal(heading, 0.785398f) : angle_sub_pal(heading, 0.785398f), sc, vf15);
            speed = flat(sc, 0.6f * FRAME);
            pos = ahead(vars->wheels + wheel, &speed);
            vu0_sin_cos(heading, sc, vf15);
            raise_to(&pos, height);
            take_from(&speed, flat(sc, FRAME));
            size = rand_range_pal(0.1f, 0.2f);
            particle_spawn_spinning_puff(&pos, &speed, 0, size, i == 0 ? 2.0f : -2.0f);
        }
    }
    if (every(puff)) {
        vu0_q jitter = vector_random_in_range_xyz(-0.15f, 0.15f);

        start = vu0_add_xyz(vu0_add_xyz(*(vars->wheels + wheel), jitter), vu0_scale_xyz(*velocity, vu0_const_x(0x41000000)));
        raise_to(&start, height + 0.1f);
        angle = rand_angle_pal();
        size = rand_range_pal(0.0f, 3.0f * FRAME);
        vu0_sin_cos(angle, sc, vf15);
        x = sc[1] * size;
        y = sc[0] * size;
        x += vec_x(*velocity) * 0.75f;
        y += vec_y(*velocity) * 0.75f;
        drift = vu0_join(vu0_xy_floats(x, y), vu0_z_float_q(rand_range_pal(3.0f * FRAME, 6.5f * FRAME)));
        particle_spawn_gray_speck(&start, &drift, 3, rand_int_pal(0x5A, 0x78));
    }
}
