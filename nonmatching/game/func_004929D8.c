/* Not matching yet: SIZE ours 400 / disc 408 (tools/try_func.py func_004929D8 --diff). Not part of the build. */
/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0;
    u8 type;
    u8 sprite;
    u8 flags;
    u32 color;
    u8 angle;
    u8 mode;
    s16 life;
    u32 fade;
    vu0_q position;
    vu0_q tail;
    vu0_q velocity;
} Streak;

typedef struct {
    s32 f0;
    u8 pad4[0xC];
} StreakInfo;

extern Streak *func_00490968(s32);
extern u8 *D_00270A94;
extern StreakInfo D_003D8CC0[];

static __inline__ u64 bits_hi(f32 f) {
    u64 r;
    __asm__("mfc1 %0, %1" : "=r"(r) : "f"(f));
    return r << 32;
}

static __inline__ vu0_q one_w(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

static __inline__ vu0_q with_w(vu0_q v, vu0_q w) {
    __asm__("vmove.w %0, %1" : "+j"(v) : "j"(w));
    return v;
}

/* Spawns a streak particle at a point, trailing half a unit behind it along the given direction. */
Streak *func_004929D8(vu0_q *position, vu0_q *velocity, u8 life, s32 color, u8 angle, f32 size) {
    Streak *particle;
    vu0_q v;
    vu0_q w;

    particle = func_00490968(0x1D);
    if (particle == 0) {
        return 0;
    }
    {
        particle->color = (color & 0xFFFFFF) | 0x80000000;
        particle->fade = (color & 0xFFFFFF) | 0x60000000;
        particle->mode = 0x22;
        particle->flags = 0x48;
        particle->type = 3;
        particle->sprite = *D_00270A94;
        w = vu0_upper(bits_hi(size));
        v = *velocity;
        particle->velocity = v;
        v = with_w(v, w);
        particle->velocity = v;
        particle->position = *position;
        w = vu0_resize(v, 0.5f);
        particle->tail = vu0_sub_xyz(*position, w);
        particle->angle = angle;
        particle->life = ((life - 5) << 8) | life;
        particle->tail = one_w(particle->tail);
        particle->position = with_w(particle->position, vu0_upper((u64)D_003D8CC0[angle].f0 << 32));
    }
    return particle;
}
