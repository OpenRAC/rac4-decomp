/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 count;
    u8 pad4[0xC];
    vu0_q points[1];
} Path;

typedef struct PathDriver PathDriver;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(PathDriver *);
} DriverVtbl;

typedef struct {
    u8 pad0[0x64];
    s32 point_index;
    f32 f68;
} PathCursor;

struct PathDriver {
    u8 pad0[0x14];
    DriverVtbl *vtable;
    u8 pad18[0x440 - 0x18];
    PathCursor cursor;
};

typedef struct {
    s32 frame_computed;
    u8 pad4[0xC];
    vu0_q direction;
    f32 yaw, pitch;
    u8 pad28[8];
} PathHeading;

extern s32 game_frame_count;
extern s32 D_00223220[2];
extern PathHeading flying_rider_target_headings[];
extern s32 int_wrap_range_pal(void *, s32, s32, s32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern f32 math_atan2_pal(f32, f32);

typedef union {
    s32 count;
    vu0_q point;
} Node;

static __inline__ vu0_q *point_ptr(Path *p, s32 i) {
    return &p->points[i];
}

static __inline__ vu0_q point_of(Path *p, s32 i) {
    return *point_ptr(p, i);
}

/* The length of a vector on the ground plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The smoothed heading of a vehicle along its path, worked out once a frame. */
PathHeading *flying_rider_target_heading(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    PathDriver *driver = *(PathDriver **)(vars + 0x470);
    PathCursor *course = &driver->cursor;
    PathHeading *heading = &flying_rider_target_headings[driver->vtable->f4C(driver)];

    if (heading->frame_computed != game_frame_count) {
        Path *path = *(Path **)(vars + 0x474);
        s32 before = int_wrap_range_pal(D_00223220, course->point_index - 1, 0, path->count - 1);
        s32 at = course->point_index;
        s32 after = int_wrap_range_pal(D_00223220, at + 1, 0, path->count - 1);
        vu0_q dir = vector_lerp(vu0_sub_xyz(((Node *)path)[at + 1].point, ((Node *)path)[before + 1].point),
                                  vu0_sub_xyz(((Node *)path)[after + 1].point, point_of(path, at)),
                                  course->f68 / vec_w(point_of(path, at)));

        vu0_normalize(&dir);
        heading->direction = vector_lerp(dir, heading->direction, 0.88f);
        heading->pitch = math_atan2_pal(length_xy(dir), vu0_lane_z(dir));
        heading->yaw = math_atan2_pal(vec_x(dir), vec_y(dir));
        heading->frame_computed = game_frame_count;
    }
    return heading;
}
