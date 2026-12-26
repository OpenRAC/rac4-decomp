/* cflags: @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 length;
} TrailPoint;

typedef struct {
    u8 pad0[0x8];
    f32 min_segment_length;
    u8 padC[0x34 - 0xC];
    s32 max_age;
    u8 pad38[0x4C - 0x38];
    f32 min_segment_length_sq;
    f32 inverse_max_age;
} TrailDef;

typedef struct {
    TrailDef *def;
    TrailPoint *points;
    u8 *ages;
    s32 capacity;
    s32 count;
    s32 head;
    s32 phase;
    u8 pad1C[0x30 - 0x1C];
    vu0_q last_position;
    vu0_q direction;
} Trail;

/* Fills p and r from the arguments and v, clamps q->f34 to 2..255 and clears *p->f8 when p->f8 is set, then sets q->f4C = q->f8 squared and q->f50 = 1 / q->f34. */
void func_004534E0(s32 a0, vu0_q v, Trail *p, TrailDef *q, TrailPoint *r, s32 b, u8 *c) {
    s32 clamped_count;

    p->ages = c;
    p->points = r;
    p->capacity = b;
    p->def = q;
    p->count = 1;
    p->head = 0;
    r->x = vec_x(v);
    r->y = vec_y(v);
    r->z = vec_z(v);
    p->points->length = 0;
    if (p->ages != 0) {
        clamped_count = q->max_age;
        if (clamped_count > 0xFF) {
            clamped_count = 0xFF;
        }
        q->max_age = (clamped_count >= 2) ? clamped_count : 2;
        *p->ages = 0;
    }
    p->last_position = v;
    qzero(&p->direction);
    p->phase = 0;
    q->min_segment_length_sq = q->min_segment_length * q->min_segment_length;
    q->inverse_max_age = 1.0f / q->max_age;
}
