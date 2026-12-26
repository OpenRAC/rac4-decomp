/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

/* Where the camera looks from. */
typedef struct {
    u8 pad0[0x50];
    vu0_q target;
} Point;

/* The state of the arm's collision test. */
typedef struct {
    u8 pad0[0x20];
    vu0_q end;             /* 0x20 */
    u8 pad30[0x38 - 0x30];
    s16 side;              /* 0x38: 1 or -1 for the side a wall is on, 2 while not known */
    u8 pad3A[2];
    f32 wide;              /* 0x3C */
    f32 stretch;           /* 0x40 */
    f32 depth;             /* 0x44 */
    s32 ignore;            /* 0x48 */
} Sweep;

typedef struct {
    u8 pad0[0x60];
    Point point;
    u8 padC0[0x180 - 0xC0];
    vu0_q arm;
    u8 pad190[0x210 - 0x190];
    Sweep sweep;
} CameraFollowData;

typedef struct {
    u8 pad0[0x30];
    vu0_q position;
    u8 pad40[0x70 - 0x40];
    CameraFollowData *follow_data;
    u8 pad74[0x94 - 0x74];
    s32 player_index;
} Camera;

typedef struct {
    u8 pad0[0x30];
    vu0_q right;
    u8 pad40[0xC4 - 0x40];
    s32 fC4;
} PlayerCameraBasis;

/* What a player sees through. */
typedef struct {
    Camera *camera;
    u8 pad4[0xC];
    PlayerCameraBasis view;
    u8 padE0[0x470 - 0xE0];
} Eye;

extern Eye D_L00_0022CBD0[];
extern vu0_q coll_hit_point[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern s32 coll_sphere_push(vu0_q *, f32, s32, s32);
extern s32 coll_sphere_secondary_pieces(vu0_q *, f32, s32);
extern s32 point_push_out_of_sphere(vu0_q *, f32);
extern s32 camera_arm_set_end(Camera *, vu0_q *, s32, s32);

static __inline__ f32 dot_from(vu0_q sum) {
    vu0_q saved[1];

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    return dot_from(vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones()));
}

static __inline__ f32 square_length(vu0_q v) {
    return dot_from(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()));
}

/* Whether two points are farther apart than reach. */
static __inline__ s32 is_farther(vu0_q a, vu0_q b, f32 reach) {
    return reach * reach < square_length(vu0_sub_xyz(a, b));
}

static __inline__ void set_place(vu0_q *to, const vu0_q *from) {
    *to = *from;
}

/* v with length one. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Pulls the end of a camera's arm out of the walls: up to three steps, each away from what it touches. */
s32 camera_arm_resolve_walls(Camera *camera) {
    CameraFollowData *follow = camera->follow_data;
    Point *point = &follow->point;
    vu0_q *arm = &follow->arm;
    u8 *sweep = (u8 *)&follow->sweep;
    s32 player = camera->player_index;
    PlayerCameraBasis *view = &D_L00_0022CBD0[player].view;
    s32 inside = 0;
    s32 moved = 0;
    s32 ignore;
    vu0_q pos;
    vu0_q way;
    f32 reach;
    CameraFollowData *seen;
    s32 i;
    s32 result;

    pos = vu0_add_xyz(point->target, *arm);
    *(s16 *)(sweep + 0x38) = 2;
    ignore = *(s32 *)(sweep + 0x48);
    seen = D_L00_0022CBD0[player].camera->follow_data;
    reach = seen->sweep.depth * seen->sweep.wide * (seen->sweep.stretch - 1.0f) + 0.35f;
    if ((u8)is_farther(camera->position, pos, reach)) {
        if (coll_test_line(&camera->position, &pos, ignore, 0, 0)) {
            vu0_q step;

            pos = coll_hit_point[0];
            step = vu0_resize_copy(coll_hit_point[2], 0.005f);
            pos = vu0_add_xyz(pos, step);
        }
    }
    for (i = 0; i < 3; i++) {
        s32 hit;

        if (point_push_out_of_sphere(&pos, reach)) {
            inside = 1;
        }
        hit = 0;
        if (coll_sphere_push(&pos, reach, ignore, view->fC4)) {
            set_place(&pos, &coll_hit_point[1]);
            hit = 1;
            moved = 1;
        }
        if (coll_sphere_secondary_pieces(&pos, reach, 0)) {
            set_place(&pos, &coll_hit_point[1]);
            hit = 1;
            moved = 1;
        }
        if (!hit) {
            break;
        }
        if (*(s16 *)(sweep + 0x38) != 0) {
            f32 across;
            s32 side;

            way = vu0_sub_xyz(coll_hit_point[0], pos);
            way = unit_of(way);
            across = dot(view->right, way);
            if (across > 0.75f) {
                side = 1;
                *(s16 *)(sweep + 0x38) = side;
            } else if (across < -0.5f) {
                side = -1;
                *(s16 *)(sweep + 0x38) = side;
            } else {
                side = 0;
                *(s16 *)(sweep + 0x38) = side;
            }
        }
    }
    result = camera_arm_set_end(camera, &pos, inside, moved);
    {
        vu0_q offset = *arm;

        *(vu0_q *)(sweep + 0x20) = vu0_add_xyz(point->target, offset);
    }
    if (*(s16 *)(sweep + 0x38) == 2) {
        *(s16 *)(sweep + 0x38) = 0;
    }
    return result;
}
