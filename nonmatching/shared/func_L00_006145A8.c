/* Not matching yet: BYTES 31/292 (tools/try_func.py func_L00_006145A8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "vu0.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct {
    f32 target;
    f32 base;
    s32 b;
    s32 a;
    f32 scale;
} Sub;
typedef struct {
    char pad0[0x4];
    s32 result;
    char pad8[0xA - 0x8];
    s16 timer;
    f32 out;
    char vec[0x20 - 0x10];
    Sub sub;
} Obj;
extern void func_003CD250(Obj *);
extern s32 func_0038CB00(s16 *);
extern s32 func_L00_005E7AC0(u8 *, s32);
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    u8 padC[4];
    u8 pad10[4];
    f32 half_growth;
    u8 pad18[4];
    s32 fade_step;
} GravityDragData;
typedef struct {
    u8 pad0[8];
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    Vec4 pos;
    GravityDragData q;
} GravityDragParticle;
extern f32 func_0038CED8(void *);

static __inline__ vu0_q scale_xy(vu0_q v, vu0_q s) {
    __asm__("vmulx.xy %0, %0, %1x" : "+j"(v) : "j"(s));
    return v;
}
void func_L00_006145A8(GravityDragParticle *particle) {
    GravityDragData *data = &particle->q;
    vu0_q scratch[2];
    vu0_q vel, next, pos, sum, root, old;

    f32 speed;
    f32 drag;
    f32 new_size;
    { u8 step = ((u8 *)data)[0x12]; s32 roll = particle->roll; roll += step; particle->roll = roll; }
    pos = vu0_add_xyz(*(vu0_q *)&particle->pos, *(vu0_q *)data);
    next = vu0_sub_z(*(vu0_q *)data, vu0_const_x(0x3B449BA6));
    sum = vu0_sum_xy(vu0_square(next));
    __asm__("vsqrt Q, %1x" : "=m"(scratch[1]) : "j"(sum));
    *(vu0_q *)&particle->pos = pos;
    *(vu0_q *)data = next;
    scratch[0] = sum;
    __asm__("vwaitq" : : );
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root));
    scratch[1] = root;
    speed = vu0_read_x(root);
    old = *(vu0_q *)data;
    drag = speed * 0.97f;
    scratch[1] = root;
    *(vu0_q *)data = scale_xy(old, vu0_float_x(drag / speed));
    if (func_005BC9B8(&particle->life) == 0) {
        new_size = particle->size + (data->half_growth + data->half_growth);
        particle->size = new_size;
        if (new_size < 15000.0f) {
            particle->size = 15000.0f;
        }
    } else if (func_L00_005E7AC0((u8 *)particle + 4, data->fade_step) != 0) {
        particle->size = 0;
        func_00607960((Obj *)particle);
    }
}
