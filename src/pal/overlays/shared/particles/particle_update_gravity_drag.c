/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    u8 padC[4];
    u8 pad10[2];
    u8 spin;
    u8 pad13;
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

extern s32 color_fade_alpha(u8 *, s32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(void *);

/* v with its x and y scaled by s.x. */
static __inline__ vu0_q scale_xy(vu0_q v, vu0_q s) {
    __asm__("vmulx.xy %0, %0, %1x" : "+j"(v) : "j"(s));
    return v;
}

/* The length of a vector's x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Moves a particle that falls, loses three percent of its sideways speed a frame and spins; it grows until its timer ends, then fades and frees itself. */
void particle_update_gravity_drag(GravityDragParticle *particle) {
    GravityDragData *data = &particle->q;
    vu0_q next, pos;
    f32 speed;
    f32 drag;
    f32 new_size;

    particle->roll += data->spin;
    pos = vu0_add_xyz(*(vu0_q *)&particle->pos, *(vu0_q *)data);
    next = vu0_sub_z(*(vu0_q *)data, vu0_const_x(0x3B8D8ECA));
    *(vu0_q *)&particle->pos = pos;
    *(vu0_q *)data = next;
    speed = length_xy(next);
    drag = (speed * 0.97f - 1.0f) * 1.2f + 1.0f;
    *(vu0_q *)data = scale_xy(*(vu0_q *)data, vu0_float_x(drag / speed));
    if (timer_tick_short(&particle->life) == 0) {
        new_size = particle->size + (data->half_growth + data->half_growth);
        particle->size = new_size;
        if (new_size < 15000.0f) {
            particle->size = 15000.0f;
        }
    } else if (color_fade_alpha((u8 *)particle + 4, data->fade_step) != 0) {
        particle->size = 0;
        particle_free(particle);
    }
}
