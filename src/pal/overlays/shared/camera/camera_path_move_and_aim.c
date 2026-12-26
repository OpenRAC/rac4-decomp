/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    f32 x, y, z, w;
} Point;

typedef struct {
    f32 angle[8];
    s32 point[8];
} Zoom;

/* A row of points; w of each is the distance to the next one. */
typedef struct {
    s32 count;
    s32 pad4[3];
    vu0_q points[1];
} Path;

typedef struct {
    s32 segment;
    f32 along;
    f32 length;
    f32 lookLength;
    f32 travelled;
    s16 f14;
    s16 timer;
} Run;

typedef struct {
    u8 pad0[0x40];
    Run run;
} CameraData;

typedef struct {
    vu0_q axes[3];
    vu0_q position;
    u8 pad40[0x30];
    CameraData *data;
    u8 pad74[0x10];
    s16 type;
    u8 pad86[0xE];
    s32 player;
} Camera;

typedef struct {
    u8 pad0[0x20];
    s32 path;
    s32 lookPath;
    s32 lookMoby;
    u8 pad2C[4];
    vu0_q lookOffset;
    vu0_q lookPoint;
    u8 pad50[0x3C];
    s32 state;
    u8 pad90[0x76];
    u8 finished;
    u8 pad107[5];
    Zoom zoom;
} Shared;

typedef struct {
    u8 pad0[0x1C];
    Shared *shared;
} CameraType;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xE0];
} Moby;

typedef struct {
    vu0_q axes[4];
    u8 pad40[0x430];
} View;

typedef struct {
    u8 pad0[0xB0];
    f32 half_fov_tangent;
} ViewFog;

extern CameraType *D_L01_00222A90;
extern Moby *D_002214F4;
extern View D_0022A110[];
extern ViewFog view_render_params;
extern Path *level_splines[];
extern s32 path_step_point_by_distance(Path *, vu0_q *, s32 *, f32 *, f32, s32);
extern f32 math_lerp_cosine(f32, f32, f32);
extern f32 math_sin(f32);
extern f32 math_cos(f32);
extern void view_setup_projection(void);

/* The length of a vector in the x lane. */
static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];

    vu0_q squares = vu0_mul(v, v);

    return vu0_sqrt(vu0_sum_lo_xyz(squares, vu0_ones()), saved);
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize_slot(&r);
    return r;
}

/* a divided by b. */
static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* A quadword of two pairs. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* The axes of an object that looks along a direction. */
static __inline__ void look(vu0_q *axes, vu0_q way, vu0_q up) {
    vu0_q front = unit_of(way);
    vu0_q top = unit_of(up);
    vu0_q side = unit_of(cross(top, front));

    axes[0] = front;
    axes[1] = side;
    axes[2] = cross(front, side);
}

/* The way from b to a. */
static __inline__ vu0_q offset_to(const vu0_q *a, const vu0_q *b) {
    vu0_q from = *b;
    return vu0_sub_xyz(*a, from);
}

/* Moves a camera along its path, sets the field of view between the points that have one, and turns it to a moby, a
   second path or a fixed point. */
void camera_path_move_and_aim(Camera *camera, s32 current, f32 step) {
    vu0_q from = camera->position;
    vu0_q way;
    vu0_q up;
    Shared *shared = D_L01_00222A90[camera->type].shared;
    Run *run = &camera->data->run;
    Path *path = level_splines[shared->path];
    s32 done;
    s32 i;

    done = path_step_point_by_distance(path, &camera->position, &run->segment, &run->along, step * 0.020000001f, 0);
    if (current != 0 && run->timer <= 0x10) {
        done = 1;
    }
    if (shared->finished != 0) {
        done = 1;
    }
    if (done) {
        shared->state = 3;
    }
    for (i = 0; i < 7; i++) {
        if (shared->zoom.point[i] < 0 || shared->zoom.point[i + 1] < 0) {
            break;
        }
        if (run->segment >= shared->zoom.point[i] && run->segment < shared->zoom.point[i + 1]) {
            f32 moved = 0.0f;
            f32 total;
            f32 half;
            s32 m;
            s32 n;

            for (m = shared->zoom.point[i]; m < run->segment; m++) {
                moved += vu0_lane_w(path->points[m]);
            }
            total = moved;
            moved += run->along;
            for (n = run->segment; n < shared->zoom.point[i + 1]; n++) {
                total += vu0_lane_w(path->points[n]);
            }
            half = math_lerp_cosine(shared->zoom.angle[i], shared->zoom.angle[i + 1], moved / total) * 0.017453292f * 0.5f;
            view_render_params.half_fov_tangent = math_sin(half) / math_cos(half);
            view_setup_projection();
        }
    }
    from = vu0_sub_xyz(from, camera->position);
    run->travelled += vu0_read_x(length(from));
    if (shared->lookMoby != -1) {
        way = vu0_sub_xyz(vu0_add_xyz(((Moby *)((s32)D_002214F4 + (shared->lookMoby << 8)))->position,
                                      vu0_turn(shared->lookOffset, D_0022A110[camera->player].axes)),
                          camera->position);
    } else if (shared->lookPath != -1) {
        vu0_q point;
        s32 segment = 0;
        f32 along = 0.0f;

        path_step_point_by_distance(level_splines[shared->lookPath], &point, &segment, &along,
                      ratio(run->travelled, run->length) * run->lookLength, 0);
        way = offset_to(&point, &camera->position);
    } else {
        way = vu0_sub_xyz(shared->lookPoint, camera->position);
    }
    up = join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3F800000, 0));
    look(camera->axes, way, up);
}
