/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x9F];
    vu0_q basis[3];
} Moby;

typedef struct {
    s32 start;
    s32 end;
    s16 growth;
    s16 base;
    s32 life;
} Config;

typedef struct {
    f32 x, y, z;
    Moby *owner;
    f32 local[3];
    Config *config;
} Vars;

typedef struct {
    u8 type;
    u8 blend;
    u8 texture;
    u8 render;
    u32 color;
    u8 roll;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern s32 game_state_l00[1];
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern u32 particle_color_mix(u32, u32, f32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Update of a jet puff: size and colour from its age, a damped velocity, and a position carried in its owner's frame
 * when it has one. */
void particle_update_jet_puff(Particle *p) {
    Vars *vars = &p->vars;
    Config *config;
    vu0_q v;

    if (vars != 0) {
        config = vars->config;
        p->size = (f32)((config->growth * (config->life - p->life)) / config->life + config->base) * 1000.0f;
        v = join(vu0_load_pair(vars->x, vars->y), vu0_load_pair(vars->z, 0));
        v = vu0_scale_xyz(v, vu0_const_x(0x3F79DB23));
        vec_unpack(&vars->x, v);
        if (game_state_l00[0] == 0 && vars->owner != 0) {
            if (vars->owner->state != 0xFE) {
                if (vars->owner->state != 0xFD) {
                    f32 *place = vars->local;
                    vu0_q local;
                    Moby *owner;

                    local = vu0_add_xyz(join(vu0_load_pair(place[0], place[1]), vu0_load_pair(place[2], 0)), v);
                    vec_unpack(place, local);
                    owner = vars->owner;
                    p->position = vu0_add_xyz(owner->position, vu0_turn(local, owner->basis));
                } else {
                    particle_free(p);
                    return;
                }
            } else {
                particle_free(p);
                return;
            }
        } else {
            p->position = vu0_add_xyz(p->position, v);
        }
        p->roll++;
        p->color = particle_color_mix(config->end, config->start, (f32)p->life / (f32)config->life);
        if (timer_tick_short(&p->life)) {
            particle_free(p);
        }
    }
}
