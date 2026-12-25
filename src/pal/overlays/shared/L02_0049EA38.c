/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 on;
    s32 sound;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern s32 D_0021DE40[1];
extern s32 D_L00_00222350[2];
extern s32 D_00221388[2];
extern void func_0044D960(void *, s32, s32, s32);
extern f32 func_00454158(f32);
extern void func_L01_00557B58(void *, const vu0_q *, s32, s32, f32, f32, s32, f32, s32, s32);
extern s32 func_L01_0062B6C0(s32, void *);
extern s32 func_004E2EF0(s32, s32, void *);
extern void func_004E2938(s32, void *);

/* Copies three rows and gives the frame a place. */
static __inline__ void copy_frame(vu0_q *out, const vu0_q *in, vu0_q place) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = place;
}

static __inline__ void scale_row(vu0_q *row, vu0_q k) {
    *row = vu0_scale_xyz(*row, k);
}

/* Draws a pulsing beam along an object while it is on and keeps its sound going; stops the sound when it is off. */
void func_L02_0049EA38(Moby *moby) {
    Vars *vars = moby->vars;

    if (vars->on) {
        vu0_q rows[4];
        vu0_q wide;
        s32 color;

        copy_frame(rows, moby->basis, moby->position);
        wide = vu0_const_x(0x40066666);
        scale_row(&rows[0], wide);
        scale_row(&rows[1], wide);
        scale_row(&rows[2], vu0_const_x(0x42C80000));
        func_0044D960(D_L00_00222350, 1, 1, 1);
        color = (fabs_asm(func_00454158(D_0021DE40[0] % 300 * 0.017453292f)) * 0.5f + 0.4f) * 128.0f;
        func_L01_00557B58(D_00221388, rows, (color << 24) | 0xFF8040, 0, -(D_0021DE40[0] % 100) / 100.0f, 0.0f, 16, 10.0f, 1, 0);
        if (!func_L01_0062B6C0(0, moby)) {
            vars->sound = func_004E2EF0(0, 4, moby);
        }
    } else if (func_L01_0062B6C0(0, moby)) {
        func_004E2938(0, moby);
    }
}
