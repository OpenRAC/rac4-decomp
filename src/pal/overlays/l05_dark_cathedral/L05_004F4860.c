/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 count;
    u8 pad4[0xC];
    vu0_q points[1];
} Path;

typedef struct Driver Driver;

typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Driver *);
} Methods;

typedef struct {
    u8 pad0[0x64];
    s32 f64;
    f32 f68;
} Course;

struct Driver {
    u8 pad0[0x14];
    Methods *f14;
    u8 pad18[0x440 - 0x18];
    Course f440;
};

typedef struct {
    s32 f0;
    u8 pad4[0xC];
    vu0_q f10;
    f32 f20, f24;
    u8 pad28[8];
} Heading;

extern s32 game_frame_count;
extern s32 D_00223220[2];
extern Heading D_L05_0039BA70[];
extern s32 func_004FF9B8(void *, s32, s32, s32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern f32 func_00454208(f32, f32);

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
Heading *func_L05_004F4860(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    Driver *driver = *(Driver **)(vars + 0x470);
    Course *course = &driver->f440;
    Heading *heading = &D_L05_0039BA70[driver->f14->f4C(driver)];

    if (heading->f0 != game_frame_count) {
        Path *path = *(Path **)(vars + 0x474);
        s32 before = func_004FF9B8(D_00223220, course->f64 - 1, 0, path->count - 1);
        s32 at = course->f64;
        s32 after = func_004FF9B8(D_00223220, at + 1, 0, path->count - 1);
        vu0_q dir = vector_lerp(vu0_sub_xyz(((Node *)path)[at + 1].point, ((Node *)path)[before + 1].point),
                                  vu0_sub_xyz(((Node *)path)[after + 1].point, point_of(path, at)),
                                  course->f68 / vec_w(point_of(path, at)));

        vu0_normalize(&dir);
        heading->f10 = vector_lerp(dir, heading->f10, 0.88f);
        heading->f24 = func_00454208(length_xy(dir), vu0_lane_z(dir));
        heading->f20 = func_00454208(vec_x(dir), vec_y(dir));
        heading->f0 = game_frame_count;
    }
    return heading;
}
