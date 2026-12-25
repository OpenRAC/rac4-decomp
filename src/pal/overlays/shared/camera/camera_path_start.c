/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct { f32 x, y, z, length; } Point;
typedef struct { s32 count; s32 pad4[3]; Point points[1]; } Path;
typedef struct { vu0_q rows[3]; } Basis;
typedef struct { Basis basis; vu0_q position; } Pose;
typedef struct { u8 pad0[0x54]; Pose *pose; u8 pad58[0x258]; s16 f2B0; u8 pad2B2[0x1BE]; } View;
typedef struct Camera {
    Pose pose;
    u8 pad40[0x30];
    u8 *state;
    u8 pad74[0x10];
    s16 index;
    u8 pad86[0xE];
    s32 player;
} Camera;
typedef struct {
    s32 f0;
    Camera *camera;
    u8 pad8[0x18];
    s32 path;
    s32 lookPath;
    u8 pad28[4];
    s32 frames;
    u8 pad30[0x50];
    s32 split;
    s32 splitStart;
    s32 splitEnd;
    u8 pad8C[0x26];
    u8 fB2;
    u8 padB3[0x4D];
    f32 speed;
    u8 started;
    u8 active;
    u8 pad106[2];
    s32 f108;
    f32 keys[8];
    s32 keyPoints[8];
} Record;
typedef struct { s32 f0, f4; f32 length; f32 lookLength; s32 f10; s16 f14; s16 frames; } Motion;
typedef struct { u8 pad0[0x1C]; Record *record; } Slot;
typedef struct { f32 f0, f4; u8 pad8[8]; vu0_q f10; f32 f20, f24; u8 pad28[8]; vu0_q f30; } Springs;
typedef struct { u8 f0[3]; u8 f3; u8 pad4[12]; } Flags;
typedef struct { u8 pad0[0xB0]; f32 fB0; } Settings;

extern Slot *D_L01_00222A90;
extern View cameras[];
extern Settings view_render_params;
extern Path *level_splines[];
extern Flags D_L01_003B6FA0;

extern f32 func_00454208(f32, f32);

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

static __inline__ f32 distance(const Point *a, const Point *b) {
    return length_of(vu0_sub_xyz(*(vu0_q *)a, *(vu0_q *)b));
}

static __inline__ f32 split_start(s32 frames, const Record *record) {
    if (record->split != 0) {
        return record->splitStart + (frames - record->splitEnd);
    }
    return 0.0f;
}

static __inline__ void set_length(Point *point, f32 length) {
    *(vu0_q *)point = vu0_set_w(*(vu0_q *)point, vu0_w_float(length));
}

/* Starts the path flythrough camera: collects the view angles from the camera path's points, stores the
   length of each segment in the point's fourth word, works out the speed from the duration and copies
   the pose of the player's view. */
void camera_path_start(Camera *camera) {
    Record *record = D_L01_00222A90[camera->index].record;
    Motion *motion = (Motion *)(camera->state + 0x40);
    Path *path;
    Path *look;
    u8 *state;
    s32 n;
    s32 i;
    s32 k;
    s32 count;
    f32 angle;
    f32 start;

    if (camera->player != 0) {
        return;
    }
    record->active = 1;
    motion->f0 = 0;
    motion->f4 = 0;
    motion->length = 0.0f;
    motion->lookLength = 0.0f;
    motion->f10 = 0;
    motion->f14 = record->fB2 ? 1 : 2;
    motion->frames = (record->frames * 5 + 2) / 6;
    count = 0;
    if (record->started == 0) {
        state = camera->state + 0x58;
        for (n = 0; n < 8; n++) {
            record->keys[n] = 0;
            record->keyPoints[n] = -1;
        }
        angle = func_00454208(1.0f, view_render_params.fB0);
        *(f32 *)(state + 0x30) = angle + angle;
        if (record->path != -1) {
            path = level_splines[record->path];
            for (i = 0; i < path->count; i++) {
                f32 length = *(f32 *)((i << 4) + (u32)path + 0x1C);

                if (length > 0.0f) {
                    record->keys[count] = length;
                    if (length > 180.0f) {
                        record->keys[count] = *(f32 *)(state + 0x30) * 57.295776f;
                    }
                    record->keyPoints[count] = i;
                    count++;
                }
                length = distance(&path->points[i], &path->points[(i + 1) % path->count]);
                set_length(&path->points[i], length);
                if (i < path->count - 1) {
                    motion->length += *(f32 *)((i << 4) + (u32)path + 0x1C);
                }
            }
        }
        D_L01_003B6FA0.f3 = 1;
        start = split_start(record->frames, record);
        record->speed = motion->length / (((record->frames - start) * 5.0f + 2.0f) / 6.0f) * 60.0f;
        if (record->lookPath >= 0) {
            look = level_splines[record->lookPath];
            for (k = 0; k < look->count; k++) {
                f32 length = distance(&look->points[k], &look->points[(k + 1) % look->count]);

                set_length(&look->points[k], length);
                if (k < look->count - 1) {
                    motion->lookLength += *(f32 *)((k << 4) + (u32)look + 0x1C);
                }
            }
        }
        {
            Springs *springs = (Springs *)camera->state;

            springs->f0 = 0.03f;
            springs->f4 = 0.2f;
            qzero_r(&springs->f10);
        }
        {
            Springs *springs = (Springs *)camera->state;

            springs->f20 = 0.03f;
            springs->f24 = 0.2f;
            qzero_r(&springs->f30);
        }
        {
            View *view = &cameras[camera->player];

            camera->pose.position = view->pose->position;
            camera->pose.basis = view->pose->basis;
        }
        record->camera = camera;
        cameras[camera->player].f2B0 = 0;
    }
    record->started = 1;
    record->f108 = 1;
}
