/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec;
typedef struct Hook { s32 (*run)(s32); } Hook;
typedef struct Moby { u8 pad0[0x10]; vu0_q position; u8 pad20[0x9C]; s16 class_id; u8 padBE[2]; vu0_q rows[3]; } Moby;
typedef struct Camera {
    vu0_q forward;
    u8 pad10[0x20];
    vu0_q position;
    u8 pad40[0x3C];
    f32 angle;
    u8 pad80[0xC];
    Moby *target;
    vu0_q lastPosition;
    vu0_q motion;
    f32 weight;
    u8 padB4[8];
    Moby *owner;
    u8 padC0[0x24];
    void (*update)(struct Camera *);
    u8 padE8[0x28];
    vu0_q aim;
    f32 range;
    u8 pad124[0x14];
    s32 tick;
} Camera;
typedef struct { u8 pad0[0x18]; Moby *moby; u8 pad1C[4]; vu0_q point; } Hit;
typedef struct { u8 pad0[0x14]; f32 height; } Body;
typedef struct { u8 pad0[0x5C]; Moby *vehicle; } Rig;

extern s32 game_frame_count;
extern s32 is_multiplayer;
extern Hit collision_hit;
extern vu0_q coll_hit_point[];
extern Moby *moby_aim_candidates[];

extern Hook *class_vtable_get(s32, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern f32 math_cos(f32);
extern Rig *moby_get_motion_vars(Moby *);
extern Body *moby_get_damage_vars(Moby *);
extern s32 func_004776D8(Moby *);
extern f32 camera_get_look_height(Camera *);
extern s32 hero_has_line_of_sight(Camera *, Moby *);
extern s32 moby_is_targetable(Camera *, Moby *);

/* The length of v. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The xyz dot product of a and b. */
static __inline__ f32 dot_of(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The distance from a to b. */
static __inline__ f32 reach(vu0_q a, vu0_q b) {
    return length_of(vu0_sub_xyz(b, a));
}

/* The point at distance along way from `from`. */
static __inline__ void put_ahead(vu0_q *to, const vu0_q *from, const vu0_q *way, f32 distance) {
    *to = vu0_add_xyz(*from, vu0_scale_xyz(*way, vu0_float_x(distance)));
}

/* The length of the vector at v. */
static __inline__ f32 length_at(const vu0_q *v) {
    return length_of(*v);
}

/* v less d. */
static __inline__ void take_from(vu0_q *v, vu0_q d) {
    *v = vu0_sub_xyz(*v, d);
}

/* The way from a to b, and how long it is. */
static __inline__ f32 way_to(vu0_q *way, vu0_q b, vu0_q a) {
    take_from(&b, a);
    *way = b;
    return length_at(way);
}

/* Picks the camera's aim target: what stands straight ahead, else the best visible object inside a cone
   round the view direction and within range. Keeps the point aimed at and how far the target moved since
   the last frame. A callback of the camera replaces all of this. */
void camera_update_aim_target(Camera *camera, s32 any) {
    vu0_q end;
    Moby *last;
    Hook *hook;
    s32 count;
    s32 i;
    s32 k;
    f32 distance;

    if (camera->update != NULL && is_multiplayer == 1) {
        if ((camera->tick & 3) == (game_frame_count & 3)) {
            camera->update(camera);
            return;
        }
        distance = reach(camera->position, camera->aim);
        put_ahead(&camera->aim, &camera->position, &camera->forward, distance);
        return;
    }
    last = camera->target;
    camera->target = NULL;
    camera->weight = 0.0f;
    end = vu0_resize_at(&camera->forward, camera->range);
    end = vu0_add_xyz(end, camera->position);
    hook = class_vtable_get(0x260A, 0, 4);
    if (hook != NULL) {
        hook->run(0);
    }
    if (coll_test_line(&camera->position, &end, 4, camera->owner, 0) != 0) {
        if (collision_hit.moby != NULL && moby_is_targetable(camera, collision_hit.moby) != 0 && (any != 0 || hero_has_line_of_sight(camera, collision_hit.moby) != 0)) {
            camera->target = collision_hit.moby;
            camera->weight = 1.0f;
        }
        camera->aim = coll_hit_point[0];
    } else {
        camera->aim = end;
    }
    if (hook != NULL) {
        hook->run(1);
    }
    if (is_multiplayer == 0 && camera->target != NULL && func_004776D8(camera->target) != 0) {
        camera->target = NULL;
        camera->aim = end;
    }
    if (camera->target == NULL) {
        Moby *mobys[16];
        Vec points[16];
        f32 weights[16];
        f32 best = 37000000.0f;
        f32 least;
        f32 zoom;
        Moby *moby;
        s32 n;

        count = 0;
        zoom = camera_get_look_height(camera) / 1.1100293f;
        least = math_cos(camera->angle * zoom);
        for (n = 15; n != -1; n--) {
        }
        for (i = 0; (moby = moby_aim_candidates[i]) != NULL; i++) {
            Body *body;
            vu0_q point;
            vu0_q way;
            vu0_q zw;
            f32 distance;
            f32 dot;
            f32 weight;
            f32 score;

            if (moby_is_targetable(camera, moby) == 0) {
                continue;
            }
            if (moby->class_id == 0x2129) {
                continue;
            }
            body = moby_get_damage_vars(moby);
            if (body == NULL) {
                continue;
            }
            zw = vu0_load_z(body->height);
            way = vu0_join(vu0_xy_const(0, 0), zw);
            point = vu0_add_xyz(vu0_turn(way, moby->rows), moby->position);
            distance = way_to(&way, point, camera->position);
            if (camera->range < distance) {
                continue;
            }
            way = vu0_scale_xyz(way, vu0_float_x(1.0f / distance));
            dot = dot_of(way, camera->forward);
            if (dot < least) {
                continue;
            }
            weight = (dot - least) / (1.0f - least);
            score = distance + distance * weight;
            if (is_multiplayer == 0 && func_004776D8(moby) != 0) {
                continue;
            }
            if (func_004776D8(moby) != 0) {
                score += 10.0f;
            }
            if (score < best) {
                best = score;
                mobys[count] = moby;
                *(vu0_q *)&points[count] = point;
                weights[count] = weight;
                count++;
                if (count >= 16) {
                    break;
                }
            }
        }
        for (k = count - 1; k >= 0; k--) {
            Moby *found = mobys[k];
            Moby *vehicle = NULL;
            Rig *rig = moby_get_motion_vars(found);

            if (rig != NULL) {
                vehicle = rig->vehicle;
            }
            if (coll_test_line(&camera->position, (vu0_q *)&points[k], 0, camera->owner, 0) == 0 || collision_hit.moby == found || collision_hit.moby == vehicle) {
                if (any != 0 || hero_has_line_of_sight(camera, mobys[k]) != 0) {
                    camera->target = mobys[k];
                    camera->weight = weights[k];
                    break;
                }
            }
        }
    }
    if (camera->target != NULL) {
        if (camera->target == last) {
            camera->motion = vu0_sub_xyz(camera->target->position, camera->lastPosition);
        }
        camera->lastPosition = camera->target->position;
    } else {
        qzero_r(&camera->motion);
    }
}
