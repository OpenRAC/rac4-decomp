/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    f32 x, y, z, w;
} Vec4;

typedef struct {
    vu0_q velocity;
    f32 floor;
    u8 spin;
    u8 pad15[3];
    s32 gravity;
    vu0_q *drift;
} Motion;

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 pad3[5];
    u8 angle;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q position;
    Motion motion;
} Particle;

f32 D_L00_0021EDA8 = 0.25f;
extern u8 *falling_wind_particle_textures[];
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Falls and moves by its velocity plus an optional drift vector, spins, grows while it uses one texture and frees
 * itself below its floor. */
void particle_update_falling_with_wind(Particle *p) {
    Motion *motion = &p->motion;
    vu0_q position;
    f32 value;
    s32 below;

    if (timer_tick_short(&p->life)) {
        p->motion.velocity = vu0_sub_z(p->motion.velocity, vu0_scalar(motion->gravity));
    }
    position = vu0_add_xyz(p->position, p->motion.velocity);
    p->position = position;
    if (motion->drift != 0) {
        position = vu0_add_xyz(position, *motion->drift);
        p->position = position;
    }
    p->angle += motion->spin;
    if (p->texture == *falling_wind_particle_textures[0]) {
        value = D_L00_0021EDA8 * 0.020000001f * 210000.0f;
        p->size += value;
    }
    value = ((Vec4 *)&p->position)->z;
    below = value < motion->floor;
    if ((u8)below) {
        particle_free(p);
    }
}
