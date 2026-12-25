/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"

/* What a particle that may keep to the player has behind its place. */
typedef struct {
    f32 dx, dy, dz;
    s32 padC;
    f32 x, y, z; /* where it is from the player */
    s32 mode;    /* 1: it keeps to the player */
} Drift;

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 pad8[2];
    s16 life;
    s32 padC;
    vu0_q pos;
    Drift drift;
} Particle;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
} Player;

extern Player *func_00510BE8(s32);
extern s32 func_00453508(s16 *);
extern void func_00490AC8(Particle *);
extern u32 func_00453C68(u32, u32, f32);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) { return pcpyld_asm(zw, xy); }

static __inline__ vu0_q moved(vu0_q place, vu0_q *step) { return vu0_add_xyz(place, *step); }

/* Moves a particle by its speed, on its own or with the player, releases it when it leaves the range of 2 to 1021 on
 * any axis or its time is up, and fades it out over its last 300 frames. */
void func_L00_006123E8(Particle *particle) {
    Drift *drift = &particle->drift;
    vu0_q speed = join(vu0_load_pair(drift->dx, drift->dy), vu0_load_pair(drift->dz, 0));
    vu0_q step = speed;
    vu0_q place;
    s32 outside;
    f32 lane;

    if (drift->mode == 1) {
        Player *player = func_00510BE8(0);
        f32 *offset = &drift->x;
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
    if ((u8)outside || func_00453508(&particle->life)) {
        func_00490AC8(particle);
    } else {
        s32 left = particle->life;

        if (left < 300) {
            particle->color = func_00453C68(particle->color & 0xFFFFFF, particle->color, (f32)(left - 1) / (f32)left);
        }
    }
}
