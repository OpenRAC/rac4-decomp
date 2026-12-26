/* cflags: @divpad -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x70];
    u8 *f70;
    u8 pad74[0x20];
    s32 player_index;
} Camera;

typedef struct {
    u8 pad00[0x24C];
    f32 radius_scale;
    f32 f250;
    f32 radius_step;
} CameraFollowData;

typedef struct {
    u8 pad00[0x70];
    CameraFollowData *f70;
} Moby;

typedef struct {
    u8 pad00[0xF0];
    s32 fF0;
    u8 padF4[0x470 - 0xF4];
} Hero;

typedef struct {
    u8 pad00[0x50];
    vu0_q pivot;
} CameraLookPoint;

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    vu0_q f0;
    vu0_q f10;
} CollisionContact;

typedef struct {
    vu0_q offset;
    u8 pad10[0x1C];
    f32 distance;
} CameraArm;

typedef struct {
    u8 pad00[0x30];
    f32 shortening;
} CameraSweep;

extern Hero player_records[];
extern s32 camera_arm_blocked_flags[2];
extern vu0_q coll_hit_point[2];

f32 segment_nearest_point_with_height(vu0_q *, vu0_q *, vu0_q *, vu0_q *, f32);
s32 coll_sphere_push(vu0_q *, s32, s32, f32);
void camera_wall_push_offset(Camera *, vu0_q *, vu0_q *, vu0_q *, vu0_q *, f32, f32);

/* The distance between two points. */
static __inline__ f32 distance(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q gap = vu0_sub_xyz(*a, *b);
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(gap, gap), vu0_ones(), acc), saved));
}

static __inline__ void put(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Adds an offset to a point. */
static __inline__ void add(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

/* Keeps a sphere of the camera arm clear of the geometry it touches: moves the position away
   from the contact, then tests again up to twice more. Returns 1 if it moved. */
/* FAKEMATCH: the test is never true for a local and leaves no code; it takes the local's address, and the stack slots are
 * given out in the order in which that happens. */
static __inline__ void touch(void *p) {
    if (p == 0) {
        *(s32 *)p = 0;
    }
}

/* Pushes the camera's wanted position away from walls near its line to the look point, up to three times; returns 1 when it moved. */
s32 camera_push_away_from_walls(Camera *camera, vu0_q *position, s32 index, f32 length, f32 radius) {
    Vector contact, closest, end, correction, start, extra;
    vu0_q pushed, delta;
    Hero *hero = &player_records[camera->player_index];
    CameraFollowData *zoom = (*(Moby **)((u8 *)player_records + camera->player_index * 0x470 - 0x100))->f70;
    u8 *follow = camera->f70;
    CameraLookPoint *point = (CameraLookPoint *)(follow + 0x60);
    register CameraArm *arm __asm__("$23") = (CameraArm *)(follow + 0x180); /* FAKEMATCH: a pin; arm and sweep tie in global-alloc but for one insn of life, and sweep would get $s7. */
    CameraSweep *sweep = (CameraSweep *)(follow + 0x210);
    f32 widest, gap, limit, far, span;
    s32 moved = 0;

    widest = zoom->radius_step * zoom->radius_scale * (zoom->f250 - 1.0f) + 0.35f;
    touch(&contact);
    touch(&closest);
    touch(&end);
    qzero_f4(&correction);
    start.q = *position;
    put(&contact.q, coll_hit_point);
    pushed = coll_hit_point[1];
    end.q = vu0_add_xyz(point->pivot, arm->offset);
    gap = segment_nearest_point_with_height(&closest.q, &contact.q, &point->pivot, &end.q, 0.0f);
    far = distance(&point->pivot, &closest.q);
    span = far / (arm->distance - sweep->shortening);
    limit = ((widest - 0.35f) * span + 0.35f) * 0.75f;
    if (gap < limit) {
        camera_wall_push_offset(camera, &correction.q, &closest.q, &contact.q, &start.q, limit - gap, length);
        moved = 1;
        *position = pushed;
        if (coll_sphere_push(position, camera_arm_blocked_flags[camera->player_index], hero->fF0, radius) != 0) {
            delta = vu0_sub_xyz(start.q, *position);
            contact.q = vu0_add_xyz(coll_hit_point[0], delta);
            gap = segment_nearest_point_with_height(&closest.q, &contact.q, &point->pivot, &end.q, 0.0f);
            far = distance(&point->pivot, &closest.q);
            span = far / (arm->distance - sweep->shortening);
            limit = ((widest - 0.35f) * span + 0.35f) * 0.75f;
            if (gap < limit) {
                camera_wall_push_offset(camera, &extra.q, &closest.q, &contact.q, &start.q, limit - gap, length);
                add(&correction.q, &correction.q, &extra.q);
                put(position, &coll_hit_point[1]);
                if (coll_sphere_push(position, camera_arm_blocked_flags[camera->player_index], hero->fF0, radius) != 0) {
                    delta = vu0_sub_xyz(start.q, *position);
                    contact.q = vu0_add_xyz(coll_hit_point[0], delta);
                    gap = segment_nearest_point_with_height(&closest.q, &contact.q, &point->pivot, &end.q, 0.0f);
                    far = distance(&point->pivot, &closest.q);
                    span = far / (arm->distance - sweep->shortening);
                    limit = ((widest - 0.35f) * span + 0.35f) * 0.75f;
                    if (gap < limit) {
                        camera_wall_push_offset(camera, &extra.q, &closest.q, &contact.q, &start.q, limit - gap, length);
                        add(&correction.q, &correction.q, &extra.q);
                    }
                }
            }
        }
    }
    {
        vu0_q total = correction.q;

        *position = vu0_add_xyz(start.q, total);
    }
    return moved;
}
