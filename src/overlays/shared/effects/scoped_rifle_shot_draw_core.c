/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x266D];
    u8 is_local;
} Player;

typedef struct {
    u8 pad0[0x36];
    u8 f36;
    u8 pad37[9];
    Player *owner;
} ScopedShotVars;

struct Moby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    ScopedShotVars *vars;
    u8 padB0[8];
    Moby *parent;
    s16 kind;
    u8 padBE[2];
    vu0_q rows[3];
};

typedef struct {
    vu0_q rows[4];
} Frame;

extern void draw_ring_strip_shell(u8 *, s32, Frame *, s32, s32, f32, f32, f32, f32, s32, s32);
extern u8 draw_camera[4];

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Queues the beam body in a frame made from the object's axes, turned so that its first axis is
   the third row. */
static __inline__ void draw(const vu0_q *rows, vu0_q center, f32 reach, f32 width, f32 size, f32 a4, s32 color) {
    Frame frame;

    vu0_q x = rows[0], y = rows[1], z = rows[2];

    frame.rows[0] = y;
    frame.rows[1] = z;
    frame.rows[2] = x;
    frame.rows[3] = center;
    draw_ring_strip_shell(draw_camera, 3, &frame, 0x1C, 0, reach, width, size, a4, color, 0);
}

/* Draws a beam between two points that fades and thins out with its strength and widens with its age. */
void scoped_rifle_shot_draw_core(Moby *moby, vu0_q from, vu0_q to, f32 strength, f32 a4, f32 age) {
    vu0_q center;
    s32 color;
    f32 width, spread, size;
    Moby *owner;
    vu0_q half = vu0_scale_xyz(vu0_sub_xyz(to, from), vu0_const_x(0x3F000000));
    f32 half_length = length(half);
    center = vu0_add_xyz(half, from);
    color = ((s32)(strength * 127.0f) << 24) | 0xAEFF;
    width = strength * -0.1f + 0.1f;
    spread = age < 35.0f ? 0.0f : (age - 35.0f) / 500.0f;
    size = spread * 0.7f + 0.25f;
    owner = moby->parent;

    if (owner != 0 && owner->state != 0xFE && owner->state != 0xFD && owner->kind == 0x1096) {
        ScopedShotVars *vars = owner->vars;

        if (vars != 0 && vars->owner != 0 && vars->owner->is_local != 0) {
            if (vars->f36 == 0) {
                size = spread * 0.2f + 0.15f;
            }
            if (vars->f36 == 1) {
                size = spread * 0.2f + 0.1f;
            }
        }
    }
    draw(moby->rows, center, half_length, width, size, a4, color);
}
