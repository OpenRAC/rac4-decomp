/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u32 color;
    s32 age;
    s16 spin_rate;
    f32 growth;
    vu0_q drift;
} Vars;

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
    Vars vars;
} Particle;

extern u8 *particle_smoke_texture_frames[];
extern Particle *particle_alloc(s32);
extern s32 rand_below_pal(s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);

/* Spawns a puff of smoke somewhere near position: it turns one way or the other, grows at a random rate and drifts
 * along drift. */
Particle *particle_spawn_drifting_smoke(vu0_q *position, s32 spin_rate, vu0_q *drift, u32 color, f32 spread, f32 slowest,
                        f32 fastest, f32 size, s32 fade_start) {
    Particle *p = particle_alloc(0x17);

    if (p != 0) {
        Vars *vars;
        f32 x, y, z;

        p->position = *position;
        p->blend = 0;
        p->kind = 0x74;
        p->render = 0x48;
        p->color = color | 0x20000000;
        vars = &p->vars;
        p->size = size;
        p->angle = 0;
        p->texture = *particle_smoke_texture_frames[0];
        x = rand_range_signed_pal(0.0f, spread);
        y = rand_range_signed_pal(0.0f, spread);
        z = rand_range_signed_pal(0.0f, spread);
        p->position = vu0_add_xyz(p->position, vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z)));
        p->position = vu0_set_w(p->position, vu0_w_float(fade_start));
        p->life = 8;
        vars->age = 0;
        vars->color = color;
        if (rand_below_pal(2)) {
            vars->spin_rate = spin_rate * 1.2f;
        } else {
            vars->spin_rate = -spin_rate * 1.2f;
        }
        vars->growth = rand_range_pal(slowest, fastest);
        vars->drift = *drift;
        vars->drift = vu0_set_w(vars->drift, vu0_w_bits(0x41C80000));
    }
    return p;
}
