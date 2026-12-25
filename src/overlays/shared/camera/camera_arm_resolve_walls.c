/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x50];
    vu0_q f50;
} LookPoint;

typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
    u8 pad30[8];
    s16 f38;
    u8 pad3A[0xE];
    s32 f48;
} Sweep;

typedef struct {
    u8 pad0[0x60];
    LookPoint f60;
    u8 padC0[0xC0];
    vu0_q f180;
    u8 pad190[0x80];
    Sweep f210;
    u8 pad25C[0x14];
} Follow;

typedef struct {
    u8 pad0[0x24C];
    f32 f24C;
    f32 f250;
    f32 f254;
} Shape;

typedef struct {
    u8 pad0[0x30];
    vu0_q f30;
    u8 pad40[0x30];
    void *f70;
    u8 pad74[0x20];
    s32 f94;
} Camera;

typedef struct {
    u8 pad0[0x30];
    vu0_q f30;
    u8 pad40[0x84];
    void *fC4;
    u8 padC8[0x348];
} View;

typedef struct {
    u8 pad0[0x50];
    Camera *f50;
    u8 pad54[0xC];
    View f60;
} Player;

typedef struct {
    vu0_q q;
} Vector;

extern Player mp_players[];
extern vu0_q coll_hit_point[];
extern vu0_q coll_push_point[];
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern s32 func_004420A0(vu0_q *, f32, s32, void *);
extern s32 func_00444CA8(vu0_q *, f32, s32);
extern s32 point_push_out_of_sphere(vu0_q *, f32);
extern s32 camera_arm_set_end(Camera *, vu0_q *, s32, s32);

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Whether a point is farther away than a distance. */
static __inline__ s32 is_beyond(vu0_q from, vu0_q to, f32 distance) {
    vu0_q gap = vu0_sub_xyz(from, to);
    s32 beyond = distance * distance < dot(gap, gap);

    return (u8)beyond;
}

static __inline__ void move_by(vu0_q *point, vu0_q step) { *point = vu0_add_xyz(*point, step); }

/* Moves a camera along its arm: out of walls, and out of the shapes that hold it, in three tries at most. hit is where the wall test
 * leaves its point. */
s32 camera_arm_resolve_walls(Camera *camera) {
    Vector end;
    Follow *follow = camera->f70;
    LookPoint *point = &follow->f60;
    vu0_q *arm = &follow->f180;
    Sweep *sweep = &follow->f210;
    s32 index = camera->f94;
    View *view = &mp_players[index].f60;
    s32 mask;
    s32 inside;
    s32 moved;
    f32 radius;
    Shape *shape;
    s32 result;
    s32 i;
    vu0_q *hit;

    end.q = vu0_add_xyz(point->f50, *arm);
    sweep->f38 = 2;
    mask = sweep->f48;
    inside = 0;
    moved = 0;
    shape = mp_players[index].f50->f70;
    radius = shape->f254 * shape->f24C * (shape->f250 - 1.0f) + 0.35f;
    if (is_beyond(camera->f30, end.q, radius) && coll_test_line(&camera->f30, &end.q, mask, 0, 0)) {
        vu0_q spot = coll_hit_point[0];

        /* FAKEMATCH: no code. local-alloc gives $v1 to the value with more uses for its life: this second use puts the wall's point in front
         * of the word of 0.005f, and the clobber leaves $v0 to the address of `coll_hit_point`, which lives beside it. */
        __asm__("" : "+r"(spot) : : "$2");
        end.q = spot;
        move_by(&end.q, vu0_resize_copy(coll_hit_point[2], 0.005f));
        /* FAKEMATCH: both arms set hit to the one address there is. With the address written in the loop, or set once in front of it,
         * loop.c or gcse puts its lui/addiu there too, and i = 0 comes one place late; the disc makes the address inside the loop. */
        hit = coll_hit_point;
    } else {
        hit = coll_hit_point;
    }
    for (i = 0; i < 3; i++) {
        s32 pushed;

        if (point_push_out_of_sphere(&end.q, radius)) {
            inside = 1;
        }
        pushed = 0;
        if (func_004420A0(&end.q, radius, mask, view->fC4)) {
            /* do { } while (0): one loop level more for this use of `coll_push_point`, so that global-alloc gives its address $s5, as on the disc. */
            do {
                end.q = coll_push_point[0];
                moved = pushed = 1;
            } while (0);
        }
        if (func_00444CA8(&end.q, radius, 0)) {
            end.q = coll_push_point[0];
            moved = pushed = 1;
        }
        if (!pushed) {
            break;
        }
        if (sweep->f38 != 0) {
            f32 facing;
            s32 side;
            vu0_q way;
            way = vu0_sub_xyz(hit[0], end.q);
            way = unit_of(way);
            facing = dot(view->f30, way);
            if (facing > 0.75f) {
                side = 1;
                sweep->f38 = side;
            } else if (facing < -0.5f) {
                side = -1;
                sweep->f38 = side;
            } else {
                sweep->f38 = 0;
            }
        }
    }
    result = camera_arm_set_end(camera, &end.q, inside, moved);
    {
        vu0_q offset = *arm;

        sweep->f20 = vu0_add_xyz(point->f50, offset);
    }
    if (sweep->f38 == 2) {
        sweep->f38 = 0;
    }
    return result;
}
