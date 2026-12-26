/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    vu0_q velocity;
    f32 f10;
    f32 growth;
    u16 age;
    u8 spin;
    u8 pad1B;
    f32 water;
} WaterSprayVars;

typedef struct {
    u8 pad0[8];
    u8 angle;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q position;
    WaterSprayVars motion;
} Particle;

extern s32 rand_below(s32);
extern void particle_spawn_drifting_puff(void *, s32, s32, f32, f32);
extern void particle_spawn_gray_speck(void *, void *, s32, s32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Updates a water spray particle: falls, grows, leaves ripples below the water and sheds drops. */
void particle_update_water_spray(Particle *p) {
    WaterSprayVars *motion = &p->motion;
    vu0_q position;
    s32 below;
    p->motion.velocity = vu0_sub_z(p->motion.velocity, vu0_float_x(vec_w(p->motion.velocity)));
    motion->f10 += 0.0075f;
    p->size = motion->growth * motion->f10 * 210000.0f;
    p->angle += motion->spin;
    position = vu0_add_xyz(p->position, motion->velocity);
    p->position = position;
    if ((u8)(below = vec_z(position) <= motion->water)) {
        if (rand_below(6) == 1) {
            particle_spawn_drifting_puff(&p->position, 0, -1, 0.4f, 31500.002f);
        }
    }
    if (rand_below(6) == 1 && (s16)motion->age >= 0x32) {
        particle_spawn_gray_speck(&p->position, motion, 1, 0x14);
    }
    motion->age++;
    if (timer_tick_short(&p->life)) {
        particle_free(p);
    }
}
