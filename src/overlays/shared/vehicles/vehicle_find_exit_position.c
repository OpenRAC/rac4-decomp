/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xBC - 0x20];
    s16 oClass;
    u8 padBE[2];
    vu0_q basis[3];
    u8 padF0[8];
    f32 heading;
} Moby;

typedef struct {
    u8 pad00[4];
    u8 flies;
    u8 pad05[0x2C - 5];
    f32 rise;
    f32 reach;
    u8 pad34[0xAC - 0x34];
    f32 (*ground)(Moby *);
} VehicleInfo;

typedef struct {
    u8 pad000[0x2F10];
    s32 index;
} Hero;

typedef struct {
    u8 pad000[0x2B0];
    Moby *moby;
    u8 pad2B4[4];
    Hero *driver;
    Hero *gunner;
    u8 pad2C0[0x2DC - 0x2C0];
    s16 type;
    u8 pad2DE[0x2E6 - 0x2DE];
    u16 tries;
    u8 pad2E8[0x324 - 0x2E8];
    VehicleInfo *info;
} Vehicle;

typedef struct {
    vu0_q center;
    vu0_q point;
    vu0_q normal;
} Contact;

typedef struct {
    u8 pad00[0x18];
    Moby *object;
    s32 kind;
    Contact contact;
    u8 pad50[0x30];
} Hit;

typedef struct {
    vu0_q at;
} Point;

extern u8 D_0021DD2D;
extern Hit collision_hit;

extern s32 random_next_int(void);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 collision_hit_material(void);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void *class_vtable_get(s32, s32, s32);
extern f32 collision_sweep_sphere(vu0_q, vu0_q, s32, f32, void *);
extern s32 collision_surface_is_unstandable(s32);
extern s32 hero_probe_capsule(vu0_q *, f32, f32, s32, void *);
extern s32 moby_has_collision(Moby *);
extern s32 vehicle_coll_test_line(vu0_q, vu0_q);

/* The offset of an angle and a length on the ground. */
static __inline__ vu0_q at_angle(f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0));
}

/* Sets the z of a vector. */
static __inline__ void set_z(vu0_q *v, f32 z)
{
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* Returns the vector at an address. */
static __inline__ vu0_q vector_at(const vu0_q *v)
{
    return *v;
}

/* Cuts the way from one point to another down to a part of it; way becomes the whole of it. */
static __inline__ void part_way(vu0_q from, vu0_q *to, vu0_q *way, f32 part)
{
    *way = vu0_sub_xyz(*to, from);
    *to = vu0_add_xyz(from, vu0_scale_xyz(*way, vu0_float_x(part)));
}

/* A point some way along a vector. */
static __inline__ void go_along(vu0_q *v, vu0_q from, vu0_q way, f32 part)
{
    *v = vu0_add_xyz(from, vu0_scale_xyz(way, vu0_float_x(part)));
}

/* A step of 0.1 along an axis. */
static __inline__ vu0_q tenth(vu0_q axis)
{
    return vu0_scale_xyz(axis, vu0_const_x(0x3DCCCCCD));
}

/* Adds a step to a vector. */
static __inline__ void add_to(vu0_q *v, vu0_q step)
{
    *v = vu0_add_xyz(*v, step);
}

/* Lowers a vector's z by 0.1. */
static __inline__ void lower(vu0_q *v)
{
    *v = vu0_sub_z(*v, vu0_const_x(0x3DCCCCCD));
}

/* Returns the squared distance between two points in x and y. */
static __inline__ f32 distance_squared_xy(vu0_q a, vu0_q b)
{
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b)));
    return vu0_read_x(sum[0]);
}

/* Whether a is nearer to a point than b is, on the ground. */
static __inline__ s32 is_nearer(vu0_q a, vu0_q b, vu0_q from)
{
    return distance_squared_xy(b, from) > distance_squared_xy(a, from);
}

/* What was hit is no place to stand on. */
#define HIT_IS_SOLID(hit)                                                                      \
    ((hit)->object == NULL || func_0046D428((hit)->object->oClass, 7, 12) != NULL ||           \
     (func_L00_005E8130((hit)->object) && func_0046D428((hit)->object->oClass, 6, 0xD0) == NULL))

/* Finds where a rider who leaves the vehicle can stand: sweeps the rider's sphere out in directions around the vehicle,
 * then down to the ground, and keeps the best place met when none is good.
 * way is read before it is set when the first test fails, as on the disc (lqc2 from 0x70($sp)): only its w is left. */
vu0_q vehicle_find_exit_position(Vehicle *vehicle, s32 driver)
{
    f32 turns[4];
    Point start;
    Point out;
    Point from;
    Point to;
    s32 again = 0;
    vu0_q way;
    vu0_q best;
    vu0_q result;
    VehicleInfo *info = vehicle->info;
    s32 count = 18;
    s32 rank;
    s32 i;
    s32 stop;
    s32 stands;
    vu0_q here;
    f32 ground;
    f32 angle;
    f32 step;
    f32 tilt;
    f32 radius;
    f32 top;
    f32 bottom;
    f32 height;
    f32 reach;
    f32 turn;
    f32 part;
    Hero *hero;

    if (info->ground != NULL) {
        ground = info->ground(vehicle->moby);
    } else {
        ground = ((f32 *)&vehicle->moby->position)[2];
    }
    step = 0.34906584f;
    if (driver) {
        angle = 1.5707964f;
        hero = vehicle->driver;
    } else {
        angle = -1.5707964f;
        step = -0.34906584f;
        hero = vehicle->gunner;
    }
    radius = 0.45f;
    top = 1.05f;
    bottom = 0.7f;
    if (hero != NULL) {
        s32 index = hero->index;

        tilt = (f32)((index + 1) / 2) * 2.0f * 0.017453292f;
        if (index & 1) {
            tilt = -tilt;
        }
    } else {
        tilt = 0.0f;
    }
    start.at = vehicle->moby->position;
    if (vehicle->moby->oClass == 0x2054) {
        start.at = vu0_add_xyz(vu0_sub_xyz(start.at, vu0_scale_xyz(vehicle->moby->basis[0], vu0_const_x(0x3EE66666))),
                            vu0_scale_xyz(vehicle->moby->basis[2], vu0_const_x(0x3D4CCCCD)));
    } else if (vehicle->moby->oClass == 0x10C2) {
        start.at = vu0_add_xyz(vu0_sub_xyz(start.at, vu0_scale_xyz(vehicle->moby->basis[0], vu0_const_x(0x3F99999A))),
                            vu0_scale_xyz(vehicle->moby->basis[2], vu0_const_x(0x3FB33333)));
        count = 9;
    }
    start.at = vu0_add_z(start.at, vu0_const_x(0x3EE66666));
    turns[0] = angle_add(tilt, -0.061086524f);
    height = top - bottom;
    turns[1] = angle_add(tilt, 0.061086524f);
    turns[2] = angle_add(tilt, -0.18325957f);
    turns[3] = angle_add(tilt, 0.18325957f);
    reach = info->reach;
    if (vehicle->type == 2) {
        angle = 3.1415927f;
    }
    turn = 0.0f;
    angle = angle_add(angle, vehicle->moby->heading);
    angle = angle_add(angle, turns[vehicle->tries & 3]);
    out.at = vu0_add_xyz(start.at, vu0_join(vu0_xy_zero(), vu0_load_z(info->rise)));
    if (vehicle->moby->oClass == 0x10C2 && !hero_probe_capsule(&start.at, radius, height, 4, vehicle->moby)) {
        return start.at;
    }
    if (hero_probe_capsule(&out.at, radius, height, 4, vehicle->moby)) {
        part = collision_sweep_sphere(start.at, out.at, 0x10004, radius, vehicle->moby);
        rank = -1;
        part_way(start.at, &out.at, &way, part);
    } else {
        rank = 0;
    }
    best = out.at;
    add_to(&best, tenth(vehicle->moby->basis[0]));
    if (random_next_int() & 1) {
        best = vu0_add_xyz(best, tenth(vehicle->moby->basis[1]));
    } else {
        best = vu0_sub_xyz(best, tenth(vehicle->moby->basis[1]));
    }
retry:
    for (i = 0; i < count; i++) {
        if (i != 0) {
            if (i & 1) {
                turn = angle_sub(step, turn);
            } else {
                turn = -turn;
            }
        }
        from.at = start.at;
        stop = 0;
        way = vu0_set_xyz(way, at_angle(angle_add(turn, angle), reach));
        to.at = vu0_add_xyz(out.at, way);
        part = collision_sweep_sphere(from.at, to.at, 0x10006, radius + 0.01f, vehicle->moby);
        if (part > 0.8f) {
            way = to.at;
            way = vu0_sub_xyz(way, from.at);
            way = vu0_scale_xyz(way, vu0_float_x(part));
            from.at = vu0_add_xyz(from.at, way);
            to.at = from.at;
            set_z(&from.at, ground - 2.0f);
            if (info->flies == 0) {
                if (!vehicle_coll_test_line(to.at, from.at)) {
                    continue;
                }
                if (collision_surface_is_unstandable(collision_hit_material())) {
                    continue;
                }
            } else if (vehicle_coll_test_line(to.at, from.at)) {
                if (collision_surface_is_unstandable(collision_hit_material())) {
                    continue;
                }
            }
            part = collision_sweep_sphere(to.at, from.at, 0x10004, radius, NULL);
            if (part > 0.0f) {
                if (collision_surface_is_unstandable(collision_hit_material())) {
                    continue;
                }
                {
                    vu0_q base = to.at;
                    vu0_q down = vu0_sub_xyz(from.at, base);

                    go_along(&from.at, base, down, part);
                    if (part >= 1.0f) {
                        if (info->flies) {
                            f32 rise = vu0_lane_z(vehicle->moby->position) - vec_z(to.at);
                            f32 level = rise / vec_z(down);

                            if (level >= 0.0f && level < 1.0f) {
                                go_along(&from.at, to.at, down, level);
                            }
                        }
                        if (rank < 1) {
                            best = from.at;
                            rank = 1;
                        }
                        continue;
                    }
                }
                lower(&from.at);
                height = height < 0.05f ? 0.05f : height;
                stands = hero_probe_capsule(&from.at, radius, height, 4, NULL);
                here = from.at;
                if (stands) {
                    if ((u8)is_nearer(here, vector_at(&collision_hit.contact.point), start.at)) {
                        if (D_0021DD2D == 0) {
                            continue;
                        }
                        if (coll_test_line(&start.at, &collision_hit.contact.point, 2, vehicle->moby, 0)) {
                            continue;
                        }
                    }
                    if (HIT_IS_SOLID(&collision_hit)) {
                        stop = 1;
                    } else {
                        to.at = vector_at(&collision_hit.contact.point);
                        lower(&to.at);
                        if (!hero_probe_capsule(&to.at, radius, height, 4, NULL)) {
                            stop = 1;
                        } else if (HIT_IS_SOLID(&collision_hit)) {
                            stop = 1;
                        }
                    }
                    {
                        vu0_q point = vector_at(&collision_hit.contact.point);

                        way = point;
                        to.at = point;
                        from.at = vu0_sub_xyz(point, vu0_join(vu0_xy_const(0, 0), vu0_z_float(radius + 0.05f)));
                        if (vehicle_coll_test_line(to.at, from.at)) {
                            if (collision_surface_is_unstandable(collision_hit_material())) {
                                continue;
                            }
                            if (rank < 4) {
                                best = point;
                                rank = 4;
                            }
                            result = collision_hit.contact.center;
                            if (stop) {
                                break;
                            }
                        } else if (rank < 3) {
                            best = point;
                            rank = 3;
                        }
                    }
                } else {
                    if (rank < 2) {
                        best = here;
                        rank = 2;
                    }
                    result = here;
                }
            }
        }
    }
    if (i >= count) {
        if (!again) {
            out.at = vu0_add_xyz(start.at, vu0_pack(vu0_xy_zero(), vu0_zw_const(0x3F000000)));
            again = 1;
            goto retry;
        }
        result = best;
    }
    return result;
}
