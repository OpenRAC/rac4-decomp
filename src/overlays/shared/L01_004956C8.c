/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x289];
    u8 x289;
    u8 pad28A[0x4DC - 0x28A];
    f32 x4DC;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0xF8 - 0xB0];
    f32 xF8;
} Moby;

extern s32 D_002239D0[2];
extern void func_0046C978(Moby *, s32, vu0_q *);
extern f32 func_004725D8(f32, f32);
extern f32 func_00453B10(f32, f32);
extern vu0_q func_004FE850(s32 *, f32, f32, f32);
extern void func_L01_004999B0(Moby *, vu0_q, vu0_q, s32, f32, f32, f32);


/* The point halfway between two points. */
static __inline__ vu0_q middle_of(vu0_q to, vu0_q from) {
    vu0_q half = vu0_const_x(0x3F000000);

    return vu0_scale_xyz(vu0_add_xyz(from, to), half);
}

/* Launches a shot from the middle of two joints along a jittered heading. */
void func_L01_004956C8(Moby *m) {
    Vars *v = m->vars;
    vu0_q a;
    vu0_q b;
    vu0_q mid;
    vu0_q vel;
    f32 yaw, pitch, r;

    func_0046C978(m, 0xF, &a);
    func_0046C978(m, 0x10, &b);
    mid = middle_of(b, a);
    yaw = func_00453B10(m->xF8, func_004725D8(-0.34906584f, 0.34906584f));
    pitch = func_004725D8(0.13962634f, 0.2617994f);
    vel = func_004FE850(D_002239D0, v->x4DC, yaw, pitch);
    r = func_004725D8(0.5f, 1.0f);
    func_L01_004999B0(m, mid, vel, 0, r, r * 2.7f, v->x289);
}
