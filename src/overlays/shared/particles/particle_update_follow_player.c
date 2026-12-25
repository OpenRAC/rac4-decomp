/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

/* What a particle that may keep to the player has behind its place. */
typedef struct {
    f32 velocity_x, velocity_y, velocity_z;
    s32 padC;
    f32 offset_x, offset_y, offset_z; /* where it is from the player */
    s32 mode;                         /* 1: it keeps to the player */
} FollowVars;

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 pad8[2];
    s16 life;
    s32 padC;
    vu0_q pos;
    FollowVars drift;
} Particle;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
} Player;

extern Player *local_hero_get(s32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern u32 color_mix(u32, u32, f32);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) { return pcpyld_asm(zw, xy); }

static __inline__ vu0_q moved(vu0_q place, vu0_q *step) { return vu0_add_xyz(place, *step); }

/* Moves a particle by its speed, on its own or with the player, releases it when it leaves the range of 2 to 1021 on
 * any axis or its time is up, and fades it out over its last 300 frames. */
void particle_update_follow_player(Particle *particle) {
    FollowVars *vars = &particle->drift;
    vu0_q speed = join(vu0_load_pair(vars->velocity_x, vars->velocity_y), vu0_load_pair(vars->velocity_z, 0));
    vu0_q step = speed;
    vu0_q place;
    s32 outside;
    f32 lane;

    if (vars->mode == 1) {
        Player *player = local_hero_get(0);
        f32 *offset = &vars->offset_x;
        vu0_q base = player->pos;
        vu0_q sum = vu0_add_xyz(base, join(vu0_load_pair(offset[0], offset[1]), vu0_load_pair(offset[2], 0)));

        particle->pos = sum;
        sum = moved(sum, &speed);
        particle->pos = sum;
        vec_unpack(offset, vu0_sub_xyz(sum, base));
    } else {
        particle->pos = moved(particle->pos, &step);
    }

    place = particle->pos;
    outside = 0;
    lane = vec_x(place);
    if (lane < 2.0f || lane > 1021.0f) {
        outside = 1;
    } else {
        lane = vec_y(place);
        if (lane < 2.0f || lane > 1021.0f) {
            outside = 1;
        } else {
            lane = vec_z(place);
            if (lane < 2.0f || lane > 1021.0f) {
                outside = 1;
            }
        }
    }
    if ((u8)outside || timer_tick_short(&particle->life)) {
        particle_free(particle);
    } else {
        s32 left = particle->life;

        if (left < 300) {
            particle->color = color_mix(particle->color & 0xFFFFFF, particle->color, (f32)(left - 1) / (f32)left);
        }
    }
}
