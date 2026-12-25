/* cflags: @divpad -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x70];
    u8 *f70;
    u8 pad74[0x20];
    s32 f94;
} Camera;

typedef struct {
    u8 pad00[0x24C];
    f32 f24C;
    f32 f250;
    f32 f254;
} Zoom;

typedef struct {
    u8 pad00[0x70];
    Zoom *f70;
} Moby;

typedef struct {
    u8 pad00[0xF0];
    s32 fF0;
    u8 padF4[0x470 - 0xF4];
} Hero;

typedef struct {
    u8 pad00[0x50];
    vu0_q f50;
} LookPoint;

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    vu0_q f0;
    vu0_q f10;
} Hit;

typedef struct {
    vu0_q f0;
    u8 pad10[0x1C];
    f32 f2C;
} Arm;

typedef struct {
    u8 pad00[0x30];
    f32 f30;
} Sweep;

extern Hero player_records[];
extern s32 D_002220E8[2];
extern vu0_q coll_hit_point[2];

f32 func_00495B90(vu0_q *, vu0_q *, vu0_q *, vu0_q *, f32);
s32 func_004420A0(vu0_q *, s32, s32, f32);
void func_L00_0058CAF0(Camera *, vu0_q *, vu0_q *, vu0_q *, vu0_q *, f32, f32);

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
    Hero *hero = &player_records[camera->f94];
    Zoom *zoom = (*(Moby **)((u8 *)player_records + camera->f94 * 0x470 - 0x100))->f70;
    u8 *follow = camera->f70;
    LookPoint *point = (LookPoint *)(follow + 0x60);
    register Arm *arm __asm__("$23") = (Arm *)(follow + 0x180); /* FAKEMATCH: a pin; arm and sweep tie in global-alloc but for one insn of life, and sweep would get $s7. */
    Sweep *sweep = (Sweep *)(follow + 0x210);
    f32 widest, gap, limit, far, span;
    s32 moved = 0;

    widest = zoom->f254 * zoom->f24C * (zoom->f250 - 1.0f) + 0.35f;
    touch(&contact);
    touch(&closest);
    touch(&end);
    qzero_f4(&correction);
    start.q = *position;
    put(&contact.q, coll_hit_point);
    pushed = coll_hit_point[1];
    end.q = vu0_add_xyz(point->f50, arm->f0);
    gap = func_00495B90(&closest.q, &contact.q, &point->f50, &end.q, 0.0f);
    far = distance(&point->f50, &closest.q);
    span = far / (arm->f2C - sweep->f30);
    limit = ((widest - 0.35f) * span + 0.35f) * 0.75f;
    if (gap < limit) {
        func_L00_0058CAF0(camera, &correction.q, &closest.q, &contact.q, &start.q, limit - gap, length);
        moved = 1;
        *position = pushed;
        if (func_004420A0(position, D_002220E8[camera->f94], hero->fF0, radius) != 0) {
            delta = vu0_sub_xyz(start.q, *position);
            contact.q = vu0_add_xyz(coll_hit_point[0], delta);
            gap = func_00495B90(&closest.q, &contact.q, &point->f50, &end.q, 0.0f);
            far = distance(&point->f50, &closest.q);
            span = far / (arm->f2C - sweep->f30);
            limit = ((widest - 0.35f) * span + 0.35f) * 0.75f;
            if (gap < limit) {
                func_L00_0058CAF0(camera, &extra.q, &closest.q, &contact.q, &start.q, limit - gap, length);
                add(&correction.q, &correction.q, &extra.q);
                put(position, &coll_hit_point[1]);
                if (func_004420A0(position, D_002220E8[camera->f94], hero->fF0, radius) != 0) {
                    delta = vu0_sub_xyz(start.q, *position);
                    contact.q = vu0_add_xyz(coll_hit_point[0], delta);
                    gap = func_00495B90(&closest.q, &contact.q, &point->f50, &end.q, 0.0f);
                    far = distance(&point->f50, &closest.q);
                    span = far / (arm->f2C - sweep->f30);
                    limit = ((widest - 0.35f) * span + 0.35f) * 0.75f;
                    if (gap < limit) {
                        func_L00_0058CAF0(camera, &extra.q, &closest.q, &contact.q, &start.q, limit - gap, length);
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
