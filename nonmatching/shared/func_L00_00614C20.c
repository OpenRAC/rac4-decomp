/* Not matching yet: BYTES 32/332 (tools/try_func.py func_L00_00614C20 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) { return pcpyld_asm(zw, xy); }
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
extern void func_00490AC8(Obj *);
extern s32 func_00453C68(s32, s32, f32);
extern s32 func_00453508(s16 *);
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    u8 padC[4];
    f32 f10;
    f32 f14;
    f32 f18;
    u8 *moby;
} MobyRelativeData;
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 pad8[2];
    s16 life;
    f32 size;
    Vec4 pos;
    MobyRelativeData q;
} MobyRelativeParticle;

#define VADD(out, b) __asm__("vadd.xyz %0, %0, %1" : "+j"(out) : "j"(b))

void func_L00_00614C20(MobyRelativeParticle *particle) {
    MobyRelativeData *data = &particle->q;
    f32 *velocity = &data->f10;

    vu0_q step, pos;

    if (data->moby != 0) {
        vu0_q offset = *(vu0_q *)data;
        VADD(offset, join(vu0_load_pair(velocity[0], velocity[1]), vu0_load_pair(velocity[2], 0)));
        *(vu0_q *)data = offset;
        { vu0_q pos = *(vu0_q *)(data->moby + 0x10);
        VADD(pos, offset);
        *(vu0_q *)&particle->pos = pos; }
    } else {
        vu0_q pos = *(vu0_q *)&particle->pos;
        VADD(pos, join(vu0_load_pair(velocity[0], velocity[1]), vu0_load_pair(velocity[2], 0)));
        *(vu0_q *)&particle->pos = pos;
    }
    if (func_00453508(&particle->life) != 0) {
        func_00490AC8((Obj *)particle);
        return;
    }
    if (data->moby != 0) {
        particle->color = func_00453C68(particle->color & 0xFFFFFF, particle->color, (f32)(particle->life - 1) / (f32)particle->life);
    } else {
        particle->color = func_00453C68(0, particle->color, (f32)(particle->life - 1) / (f32)particle->life);
    }
}
