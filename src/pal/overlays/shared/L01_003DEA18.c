/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct {
    u8 pad0[0x30];
    vu0_q position;
} Mark;

typedef struct {
    u8 pad0[0xC0];
    vu0_q basis[3];
} Frame;

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x50 - 0x1C];
    Mark *target;
    u8 pad54[0x190 - 0x54];
    vu0_q eye_position;
    u8 pad1A0[8];
    f32 f1A8;
    u8 pad1AC[0x240 - 0x1AC];
    Frame *camera;
    u8 pad244[0x260 - 0x244];
    f32 f260;
    u8 pad264[0x470 - 0x264];
} CameraSlot;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x67 - 0x20];
    u8 f67;
} Moby;

extern CameraSlot cameras[];
extern f32 angle_distance(f32, f32);

/* How far v reaches along the unit vector n. */
static __inline__ f32 reach(vu0_q v, vu0_q n) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(v, n), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Keeps an object on the mark that its camera slot points to, in the plane of the view: far out when the mark is too
   near the eye or the view turns away, and at a fixed place when there is no mark. */
void func_L01_003DEA18(Moby *self) {
    CameraSlot *slot = &cameras[self->f67];
    vu0_q gap, flat;

    if (slot->target != NULL) {
        f32 depth;

        self->position = slot->target->position;
        gap = vu0_sub_xyz(self->position, slot->eye_position);
        flat = gap;
        {
            const vu0_q *m = slot->camera->basis;

            depth = reach(flat, m[2]);
            flat = vu0_sub_xyz(flat, vu0_scale_xyz(m[2], vu0_float_x(depth)));
        }
        if (fabs_asm(depth) < 2.5f) {
            struct { u8 on; } hide;
            vu0_q saved[2];

            hide.on = 0;
            if (vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(flat), vu0_ones()), saved)) < 0.1f || angle_distance(slot->f1A8, slot->f18) < 2.3561945f || slot->f260 < 0.002f) {
                hide.on = 1;
            }
            if (hide.on) {
                self->position = vu0_set_xyz(self->position, vu0_pack(vu0_pair_const(0x41700000, 0x41700000), vu0_pair_const(0x41700000, 0)));
            } else {
                const vu0_q *m = slot->camera->basis;
                vu0_q x, step;

                flat = self->position;
                depth = reach(flat, m[2]);
                x = vu0_float_x(depth);
                step = m[2];
                step = vu0_scale_xyz(step, x);
                flat = vu0_sub_xyz(flat, step);
                depth = reach(slot->eye_position, m[2]);
                x = vu0_float_x(depth);
                step = m[2];
                step = vu0_scale_xyz(step, x);
                flat = vu0_add_xyz(flat, step);
                self->position = flat;
            }
        }
    } else {
        self->position = vu0_set_xyz(self->position, vu0_pack(vu0_pair_const(0x40A00000, 0x40A00000), vu0_pair_const(0x40A00000, 0)));
    }
}
