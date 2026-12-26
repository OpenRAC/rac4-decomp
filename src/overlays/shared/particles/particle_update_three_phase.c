/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u32 velocity0, velocity1;
    u32 color0, color1;
    s16 duration0, duration1, duration2, size0, size1;
} Phases;

typedef struct {
    u8 type;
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

extern s32 game_frame_count;
extern vu0_q vector_unpack_scaled_bytes(const u32 *);
extern u32 color_mix(u32, u32, f32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* end + (start - end) * t, on the three axes. */
static __inline__ vu0_q vec_blend(vu0_q end, vu0_q start, vu0_q t) {
    __asm__("vaddax.xyz ACC, %0, $vf0x" : "+j"(end));
    __asm__("vmsubax.xyz ACC, %0, %1x" : "+j"(end) : "j"(t));
    __asm__("vmaddx.xyz %0, %1, %2x" : "+j"(end) : "j"(start), "j"(t));
    return end;
}

/* Particle update in three phases: it fades in, blends from one velocity and size to the next, then fades out. */
void particle_update_three_phase(Particle *p) {
    Phases *phases = &p->phases;
    vu0_q step;
    f32 t;

    if (game_frame_count & 1) {
        p->angle++;
    }
    if (phases->duration0 != 0) {
        *(volatile u32 *)0x10000000 = 0;
        step = vector_unpack_scaled_bytes(&phases->velocity0);
        p->position = vu0_add_xyz(p->position, step);
        t = (f32)p->life / (f32)phases->duration0;
        p->color = color_mix(phases->color0 & 0xFFFFFF, phases->color0, 1.0f - t);
        p->size = phases->size0 * 1000;
        if (timer_tick_short(&p->life)) {
            phases->duration0 = 0;
            p->life = phases->duration1;
        }
    } else if (phases->duration1 != 0) {
        vu0_q start;
        f32 remaining;
        start = vector_unpack_scaled_bytes(&phases->velocity0);
        step = vector_unpack_scaled_bytes(&phases->velocity1);
        remaining = (f32)p->life / (f32)phases->duration1;
        step = vec_blend(step, start, vu0_float_x(remaining));
        p->position = vu0_add_xyz(p->position, step);
        p->size = ((phases->size0 - phases->size1) * remaining + phases->size1) * 1000.0f;
        p->color = color_mix(phases->color1, phases->color0, remaining);
        if (timer_tick_short(&p->life)) {
            phases->duration1 = 0;
            p->life = phases->duration2;
        }
    } else {
        step = vector_unpack_scaled_bytes(&phases->velocity1);
        p->position = vu0_add_xyz(p->position, step);
        p->color = color_mix(phases->color1 & 0xFFFFFF, phases->color1, (f32)p->life / (f32)phases->duration2);
        p->size = phases->size1 * 1000;
        if (timer_tick_short(&p->life)) {
            particle_free(p);
        }
    }
}
