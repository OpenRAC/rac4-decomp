/* Not matching yet: BYTES 38/300 (tools/try_func.py func_L01_004956C8 --diff). Not part of the build. */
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

static __inline__ vu0_q add2(vu0_q a, vu0_q b) { vu0_q r; __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "0"(a), "j"(b)); return r; }
static __inline__ void addp(vu0_q *o, vu0_q *a, vu0_q *b) { __asm__("vadd.xyz %0, %1, %2" : "=j"(*o) : "0"(*a), "j"(*b)); }
static __inline__ vu0_q scl(vu0_q v, vu0_q f) { vu0_q r; __asm__("vmulx.xyz %0, %1, %2x" : "=j"(r) : "0"(v), "j"(f)); return r; }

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
    { vu0_q h = vu0_scalar(0x3F000000); __asm__("vadd.xyz %0, %1, %2" : "=j"(mid) : "0"(a), "j"(b)); mid = vu0_scale_xyz(mid, h); }
    yaw = func_00453B10(m->xF8, func_004725D8(-0.34906584f, 0.34906584f));
    pitch = func_004725D8(0.13962634f, 0.2617994f);
    vel = func_004FE850(D_002239D0, v->x4DC, yaw, pitch);
    r = func_004725D8(0.5f, 1.0f);
    func_L01_004999B0(m, mid, vel, 0, r, r * 2.7f, v->x289);
}
