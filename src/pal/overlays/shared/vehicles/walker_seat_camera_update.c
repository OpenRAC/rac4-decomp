/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Player Player;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Player *);
} PlayerVtbl;

struct Player {
    u8 pad0[0x14];
    PlayerVtbl *vt;
    u8 pad18[0x266D - 0x18];
    u8 is_local;
    u8 pad266E[0x2EFC - 0x266E];
    vu0_q *view;
};

typedef struct {
    u8 pad0[0x2B8];
    Player *f2B8;
    Player *f2BC;
} Owner;

typedef union {
    vu0_q q;
    struct {
        f32 x;
        f32 y;
        f32 z;
        f32 w;
    } v;
} Vec4;

typedef struct {
    u8 pad0[0x2B0];
    u8 blocked[4];
} PartVars;

typedef struct {
    u8 pad0[0x10];
    Vec4 f10;
    u8 state;
    u8 pad21[0xAC - 0x21];
    PartVars *pvars;
    u8 padB0[0x10];
    vu0_q basis[3];
    Vec4 fF0;
} Moby;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} View;

typedef struct {
    u8 pad0[0x2E0];
    Owner *f2E0;
    f32 f2E4;
    f32 f2E8;
    u8 pad2EC[8];
    Moby *f2F4;
    u8 pad2F8[0x334 - 0x2F8];
    f32 f334;
    u8 pad338[0x390 - 0x338];
    vu0_q f390;
    Vec4 f3A0;
    vu0_q f3B0;
    Vec4 f3C0;
} Obj;

extern View walker_driver_camera_back_vectors;
extern View D_L01_003AB8B0;
View *walker_driver_camera_backs = &walker_driver_camera_back_vectors;
View *D_L01_00222538 = &D_L01_003AB8B0;
f32 D_L01_0022255C = 1.5f;
extern s32 D_00223220;
extern f32 angle_add_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern vu0_q vector_turn_around_axis(void *, vu0_q, vu0_q, vu0_q, s32, f32, f32, s32);
extern vu0_q vector_turn_toward(void *, vu0_q, vu0_q, s32, f32, f32, s32);
extern void ridden_vehicle_set_collision(Moby *, s32);
extern f32 collision_sweep_sphere(vu0_q, vu0_q, f32, s32, void *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void camera_scripted_set_position(s32, vu0_q);
extern void camera_scripted_set_angles(s32, vu0_q *);

/* A vector moved up. */
static __inline__ vu0_q raised(const vu0_q *v, f32 z) {
    return vu0_add_z(*v, vu0_float_x(z));
}

/* The sum of two vectors in x, y and z. */
static __inline__ void add_to(const vu0_q *a, vu0_q b, vu0_q *out) {
    *out = vu0_add_xyz(*a, b);
}

/* The z axis, also left in a slot of the caller's. */
static __inline__ vu0_q up_axis(vu0_q *slot) {
    vu0_q up = vu0_rotated_axis();

    *slot = up;
    return up;
}

/* The length of a vector's level part. */
static __inline__ f32 level_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Moves the camera of a gun for its first or second player: turns it towards the wanted angles, eases its offset, pulls
   it in front of what is in the way and shows it to the player. */
void walker_seat_camera_update(Moby *moby, Obj *obj, vu0_q eye, vu0_q offset, Vec4 *wanted, s32 first) {
    Vec4 turn;
    Vec4 *angles = &turn;
    vu0_q place, from;
    vu0_q *aim;
    Vec4 *old;
    f32 *height;
    f32 rate;
    f32 part;
    f32 rise = 0.0f;

    turn = *wanted;
    if (first) {
        height = &obj->f2E8;
        aim = &obj->f390;
        old = &obj->f3A0;
        rate = 1.0f;
    } else {
        height = &obj->f334;
        aim = &obj->f3B0;
        old = &obj->f3C0;
        rate = D_L01_0022255C;
    }
    {
        f32 step;

        step = angle_sub_pal(angles->v.y, old->v.y) * 0.05668197f;
        angles->v.y = angle_add_pal(old->v.y, step * rate);
        step = angle_sub_pal(angles->v.z, old->v.z) * 0.05668197f;
        angles->v.z = angle_add_pal(old->v.z, step * rate);
    }
    *old = *angles;
    if (moby->state == 3) {
        if (level_length(*aim) < 0.01f) {
            Player *player = first ? obj->f2E0->f2B8 : obj->f2E0->f2BC;

            *aim = vu0_sub_xyz(player->view[0], moby->f10.q);
            old->q = player->view[1];
            if (level_length(*aim) < 0.01f) {
                if (first) {
                    *aim = vu0_turn(walker_driver_camera_backs->f10, moby->basis);
                } else {
                    *aim = vu0_turn(D_L01_00222538->f10, moby->basis);
                }
                old->q = moby->fF0.q;
            }
        }
        {
            vu0_q axis[1];

            place = vector_turn_around_axis(&D_00223220, *aim, offset, up_axis(axis), 0, 0.038388934f * rate, 0.0f, 1);
        }
    } else {
        if (obj->f2F4 != 0 && obj->f2F4->state != 3) {
            PartVars *vars = obj->f2F4->pvars;
            s32 i;

            for (i = 0; i < 4; i++) {
                if (vars->blocked[i]) {
                    rise = vu0_lane_z(moby->f10.q) - *height;
                    break;
                }
            }
        } else {
            rise = 0.0f;
        }
        place = vector_turn_toward(&D_00223220, *aim, raised(&offset, rise), 0, 0.038388934f * rate, 0.0f, 1);
        place = vu0_sub_z(place, vu0_float_x(rise * 0.65f));
        rise = vu0_lane_z(place) - vu0_lane_z(*aim);
        if (__builtin_fabsf(rise) > 0.1f) {
            rise = rise < 0.1f ? rise : 0.1f;
            rise = rise > -0.1f ? rise : -0.1f;
            place = vu0_set_z(place, vu0_float_x(vu0_lane_z(*aim) + rise));
        }
    }
    *aim = place;
    {
        vu0_q position = moby->f10.q;

        *height = vec_z(position);
        place = vu0_add_xyz(place, position);
    }
    ridden_vehicle_set_collision(moby, 0);
    {
        vu0_q xy = vu0_xy_const(0, 0);
        vu0_q top;

        add_to(&moby->f10.q, vu0_join(xy, vu0_z_const(0x40133333)), &top);
        add_to(&eye, vu0_join(xy, vu0_z_const(0x3F4CCCCD)), &from);
        part = collision_sweep_sphere(top, from, 0.41f, 0x20004, moby);
        if (part < 1.0f) {
            from = vector_lerp(top, from, part);
        }
    }
    part = collision_sweep_sphere(from, place, 0.4f, 0x20004, moby);
    if (part < 1.0f) {
        place = vector_lerp(from, place, part);
        *aim = vu0_sub_xyz(place, moby->f10.q);
    }
    ridden_vehicle_set_collision(moby, 1);
    {
        Player *player = first ? obj->f2E0->f2B8 : obj->f2E0->f2BC;

        if (player != 0 && player->is_local != 0) {
            camera_scripted_set_position(player->vt->f4C(player), place);
            camera_scripted_set_angles(player->vt->f4C(player), &angles->q);
        }
    }
    if (first) {
        obj->f2E4 = angles->v.z;
    }
}
