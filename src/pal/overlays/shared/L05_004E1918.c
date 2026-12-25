/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec4;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    void *f1C;
} Entry;

extern f32 fabsf(f32);
extern f32 func_00454208(f32, f32);
extern f32 func_004767E0(f32 *pos, f32 target, f32 *vel, f32 step, f32 accel, f32 maxSpeed, s32 mode);
extern void func_0046D258(u8 *, s32, vu0_q *);
extern Entry *sound_from_handle(s16);
extern void func_004E0E88(s32 *, s32, s32);
extern void sound_stop_handle(s32);
extern void func_L01_0059DF50(void *, vu0_q, void *, void *);
extern vu0_q D_L00_00222390;

void func_L05_004E1918(u8 *moby)
{
    Vec4 local;
    vu0_q saved[2];
    Vec4 a, b;
    vu0_q d, d2;
    f32 angle;
    u8 *vars;
    Entry *entry;

    local.q = *(vu0_q *)(moby + 0xF0);
    vars = *(u8 **)(moby + 0xAC);
    angle = func_00454208(vec_x(*(vu0_q *)(vars + 0x130)) - vec_x(*(vu0_q *)(moby + 0x10)),
                          vec_y(*(vu0_q *)(vars + 0x130)) - vec_y(*(vu0_q *)(moby + 0x10)));
    func_004767E0((f32 *)(moby + 0xF8), angle, (f32 *)(vars + 0x250), 0.0033510325f, 0.0050265486f, 0.25132743f, 0);
    func_0046D258(moby, 0, &a.q);
    func_0046D258(moby, 1, &b.q);
    d = vu0_sub_xyz(vu0_lerp_xyz(a.q, b.q, vu0_const_x(0x3F000000)), *(vu0_q *)(vars + 0x130));
    d2 = vu0_sum_xy(vu0_square(d));
    d2 = vu0_sqrt_slot_into(d2, &saved[0], d2);
    saved[1] = d2;
    angle = func_00454208(vu0_read_x(d2), vec_z(d));
    func_004767E0((f32 *)(vars + 0x260), angle, (f32 *)(vars + 0x254), 0.0033510325f, 0.0050265486f, 0.25132743f, 0);
    *(f32 *)(vars + 0x238) = *(f32 *)(vars + 0x1B8) = *(f32 *)(vars + 0x260);
    if (moby[0x20] == 3) {
        func_004E0E88((s32 *)(vars + 0x274), (s32)moby, 3);
    } else if (fabsf(*(f32 *)(vars + 0x250)) > 0.0f) {
        func_004E0E88((s32 *)(vars + 0x274), (s32)moby, 4);
    } else {
        entry = sound_from_handle(*(s16 *)(vars + 0x274));
        if (entry != 0 && moby == entry->f1C && entry->f10 != 0) {
            sound_stop_handle(*(s32 *)(vars + 0x274));
            *(s32 *)(vars + 0x274) = -1;
        }
    }
    func_L01_0059DF50(vars + 0x50, D_L00_00222390, &local, moby + 0xF0);
}
