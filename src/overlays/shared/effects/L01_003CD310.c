/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"

typedef struct {
    u8 pad0[0x54];
    s32 group;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x20];
    s32 *cuboids;
    u8 pad24[0xC];
} Group;

typedef struct {
    u8 pad0[0x20];
    Group groups[1];
} GroupTable;

typedef struct {
    vu0_q axes[3];
    union {
        vu0_q position;
        struct {
            u8 pad30[0xC];
            f32 f3C;
        } side;
    } at;
    u8 pad40[0x3C];
    f32 radius;
} Cuboid;

extern GroupTable *D_00222C18;
extern Cuboid *level_cuboids;
extern vu0_q camera_position;
extern s32 D_00390250[];

Moby *D_00220B70 = NULL;

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* The distance of two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    return length(vu0_sub_xyz(a, b));
}

static __inline__ s32 at_least(s32 value, s32 low) {
    return value >= low ? value : low;
}

static __inline__ s32 at_most(s32 value, s32 high) {
    return high < value ? high : value;
}

/* Works out how finely a rectangle on a cuboid's face is divided: by the size of its sides against the face and its
 * distance from the camera. */
void func_L01_003CD310(s32 index, vu0_q across, vu0_q up, s32 *columns, s32 *rows, s32 *step, s32 fine_detail) {
    Vars *vars;
    Cuboid *cuboid;
    vu0_q eye;
    s32 count;
    f32 long_across, long_up;
    f32 width, height, part_across, part_up, away;

    if (D_00220B70 == NULL) {
        *columns = 0;
        *rows = 0;
        *step = 1;
        return;
    }
    vars = D_00220B70->vars;
    cuboid = &level_cuboids[(vars->group + D_00222C18->groups)->cuboids[D_00390250[index]]];
    eye = camera_position;
    width = length(cuboid->axes[1]) * 2.0f;
    height = length(cuboid->axes[2]) * 2.0f;
    long_across = length(across);
    long_up = length(up);
    part_across = long_across / width;
    part_up = long_up / height;
    away = distance(eye, cuboid->at.position);
    if (away <= 1.0f) {
        *columns = part_across * 40.0f;
        *rows = part_up * 32.0f;
    } else {
        s32 flat = 0;
        f32 near, scale, size, parts;
        s32 most_columns, most_rows;

        if (vu0_load_f(&cuboid->at.side.f3C) == 0.0f) {
            flat = 1;
        }
        near = 1.0f / away;
        scale = 4.0f;
        if (fine_detail) {
            scale = 5.0f;
        }
        most_columns = part_across * 40.0f;
        most_rows = part_up * 32.0f;
        size = width * part_across;
        parts = size * near * scale + 0.0f;
        *columns = parts;
        size = height * part_up;
        parts = size * near * scale + 0.0f;
        *rows = parts;
        if (flat) {
            *columns = at_least(at_most(*columns, most_columns), 5);
            *rows = at_least(at_most(*rows, most_rows), 5);
        } else {
            *columns = at_least(at_most(*columns, most_columns), 2);
            *rows = at_least(at_most(*rows, most_rows), 2);
        }
    }
    count = 150 / ((*columns + 1) * 2);
    count = count <= 32 ? count : 32;
    *step = at_least(count, 1);
}
