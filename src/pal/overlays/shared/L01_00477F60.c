/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xF4];
    u8 fF4;
} Vars;

typedef struct {
    vu0_q f0, f10;
    u8 pad20[0xAC - 0x20];
    Vars *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
} Moby;

extern vu0_q D_L00_0022CAC0;
extern u8 D_L01_003A99B0[];
extern u8 D_L01_003A9AB8[];
extern u8 D_L01_003A9B68[];
extern void func_L01_00477200(Moby *, void *, s32, vu0_q *, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L01_00477728(Moby *, vu0_q *, f32, vu0_q, f32);
extern void func_L01_00477A00(Moby *, vu0_q *, vu0_q, f32, f32);
extern void func_L01_00656928(vu0_q *);
extern void func_L01_00656E10(vu0_q *, const vu0_q *, vu0_q);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;
    vu0_q *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* The quaternion of a turn around a unit axis. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    return vu0_sub_y_w(vu0_scale_xyz(axis, lanes), vu0_clear(), lanes);
}

/* A frame turned around its second axis and moved to a point. */
static __inline__ void tilt(vu0_q *out, const vu0_q *in, f32 angle, const vu0_q *pos) {
    func_L01_00656E10(out, in, axis_quat(in[1], angle));
    func_L01_00656928(out);
    out[3] = *pos;
}

/* Draws the parts of a charging weapon, tilted a little and brighter the longer it has charged. */
void func_L01_00477F60(Moby *moby) {
    vu0_q m[4];
    Vars *vars = moby->fAC;
    s32 full;
    f32 fade, glow;
    vu0_q dir;

    tilt(m, moby->fC0, 0.06981317f, &moby->f10);
    full = 6;
    if (vars->fF4 <= full) {
        fade = (f32)vars->fF4 / (f32)full;
    } else {
        fade = 1.0f;
    }
    glow = vars->fF4 / 12.0f;
    dir = unit_of(vu0_sub_xyz(moby->f10, D_L00_0022CAC0));
    func_L01_00477200(moby, D_L01_003A99B0, 6, m, 5.0f, 0.6f, glow, fade, 2.0f, 1.5f, 1.0f, 0x39, 0, 0x70ED, 0x2752, 16);
    func_L01_00477200(moby, D_L01_003A9AB8, 4, m, 5.0f, 0.4f, glow, fade, -3.0f, 1.5f, 1.0f, 0x43, 0, 0x70ED, 0x2752, 16);
    func_L01_00477200(moby, D_L01_003A9B68, 4, m, 7.0f, 0.4f, glow, fade, -1.0f, 1.5f, 1.0f, 0x43, 0, 0x70ED, 0x2752, 8);
    func_L01_00477728(moby, m, glow, dir, fade);
    func_L01_00477A00(moby, m, dir, glow, glow);
}
