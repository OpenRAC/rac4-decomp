/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u32 velocity0, velocity1;
    u32 color0, color1;
    s16 duration0, duration1, duration2, size0, size1;
} Phases;

typedef struct {
    u8 f0;
    u8 blend;
    u8 texture;
    u8 render;
    u32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Phases phases;
} Particle;

extern s32 D_0021DDB8;
extern vu0_q func_00478F50(const u32 *);
extern u32 func_00453C68(u32, u32, f32);
extern s32 func_00453508(s16 *);
extern void func_00490AC8(Particle *);

/* end + (start - end) * t, on the three axes. */
static __inline__ vu0_q vec_blend(vu0_q end, vu0_q start, vu0_q t) {
    __asm__("vaddax.xyz ACC, %0, $vf0x" : "+j"(end));
    __asm__("vmsubax.xyz ACC, %0, %1x" : "+j"(end) : "j"(t));
    __asm__("vmaddx.xyz %0, %1, %2x" : "+j"(end) : "j"(start), "j"(t));
    return end;
}

/* Particle update in three phases: it fades in, blends from one velocity and size to the next, then fades out. */
void func_L00_006094A8(Particle *p) {
    Phases *s = &p->phases;
    vu0_q step;
    f32 t;

    if (D_0021DDB8 & 1) {
        p->angle++;
    }
    if (s->duration0 != 0) {
        *(volatile u32 *)0x10000000 = 0;
        step = func_00478F50(&s->velocity0);
        p->position = vu0_add_xyz(p->position, step);
        t = (f32)p->life / (f32)s->duration0;
        p->color = func_00453C68(s->color0 & 0xFFFFFF, s->color0, 1.0f - t);
        p->size = s->size0 * 1000;
        if (func_00453508(&p->life)) {
            s->duration0 = 0;
            p->life = s->duration1;
        }
    } else if (s->duration1 != 0) {
        vu0_q start;
        f32 remaining;
        start = func_00478F50(&s->velocity0);
        step = func_00478F50(&s->velocity1);
        remaining = (f32)p->life / (f32)s->duration1;
        step = vec_blend(step, start, vu0_float_x(remaining));
        p->position = vu0_add_xyz(p->position, step);
        p->size = ((s->size0 - s->size1) * remaining + s->size1) * 1000.0f;
        p->color = func_00453C68(s->color1, s->color0, remaining);
        if (func_00453508(&p->life)) {
            s->duration1 = 0;
            p->life = s->duration2;
        }
    } else {
        step = func_00478F50(&s->velocity1);
        p->position = vu0_add_xyz(p->position, step);
        p->color = func_00453C68(s->color1 & 0xFFFFFF, s->color1, (f32)p->life / (f32)s->duration2);
        p->size = s->size1 * 1000;
        if (func_00453508(&p->life)) {
            func_00490AC8(p);
        }
    }
}
