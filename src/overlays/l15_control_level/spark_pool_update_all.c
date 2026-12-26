/* cflags: -mvu0-use-vf0-vf15 */
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef struct {
    vu0_q pos;
    f32 rise_speed;
    f32 rise_accel;
    f32 size;
    f32 alpha;
    s32 life_frames;
    s32 frames_left;
    f32 spread;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 type;
    u8 pad40[0x10];
} PoolSpark;

extern PoolSpark spark_pool[];
extern s32 spark_pool_is_used(s32);
extern void spark_pool_free(s32);
extern void effect_draw_refracting_glow(PoolSpark *, s32, s32, f32, f32, f32);
extern s32 timer_tick(s32 *);

/* Fades and draws one spark that is in the air, lifts it, and frees it when its time is over. */
static __inline__ void step(PoolSpark *p, s32 i) {
    if (p->type == 2) {
        s32 half = p->life_frames >> 1;
        f32 t;
        f32 z;
        if (half < p->frames_left) {
            t = 1.0f - (f32)(p->frames_left - half) / (f32)half;
        } else {
            t = (f32)p->frames_left / (f32)half;
        }
        p->alpha = (f32)(s32)(t * 64.0f);
        effect_draw_refracting_glow(p, (s32)p->alpha, 0, p->size, p->spread, 0.08f);
        z = vu0_lane_by(p->pos, 2) + p->rise_speed;
        p->rise_speed += p->rise_accel;
        p->pos = vu0_set_z(p->pos, vu0_float_x(z));
        if (timer_tick(&p->frames_left) != 0) {
            spark_pool_free(i);
        }
    }
}

/* Updates every spark in use of the pool of 256. */
void spark_pool_update_all(void)
{
    s32 i;

    for (i = 0; i < 256; i++) {
        if (spark_pool_is_used(i) != 0) {
            step(&spark_pool[i], i);
        }
    }
}
