/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    s32 x, y, z;
} Point;

typedef struct {
    Point velocity;
    s32 unkC;
    Point offset;
    s32 attached;
} State;

typedef struct {
    u8 unk0[4];
    u32 color;
    u8 unk8[2];
    s16 time;
    f32 size;
    vu0_q pos;
    State state;
} Particle;

extern u8 *local_hero_get_pal(s32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern u32 color_mix_pal(u32, u32, f32);

/* The point as a vector, with w 0. */
static __inline__ vu0_q load_point(const Point *p) {
    vu0_q xy = vu0_load_pair(p->x, p->y);
    vu0_q zw = vu0_load_pair(p->z, 0);

    return pcpyld_asm(zw, xy);
}

/* Whether one of the three lanes is outside 2 to 1021. */
static __inline__ s32 outside(vu0_q v) {
    vu0_q p = v;
    s32 bad = 0;
    f32 f = vec_x(p);

    if (f < 2.0f || f > 1021.0f) {
        bad = 1;
    } else {
        f = vec_y(p);
        if (f < 2.0f || f > 1021.0f) {
            bad = 1;
        } else {
            f = vec_z(p);
            if (f < 2.0f || f > 1021.0f) bad = 1;
        }
    }
    return (u8)bad;
}

/*
 * Moves a particle by its velocity, or, if it is attached, puts it at the
 * owner's position plus its offset and moves the offset on. Releases it outside
 * the map or when its time is over, and fades it in its last 250 frames.
 * v is the vector in hand: first the velocity, later the position.
 */
void particle_update_follow_player(Particle *e) {
    State *state = &e->state;
    vu0_q velocity = load_point(&state->velocity);
    s32 attached = state->attached;
    vu0_q v = velocity;

    if (attached == 1) {
        u8 *owner = local_hero_get_pal(0);
        Point *offset = &state->offset;
        vu0_q base = *(vu0_q *)(owner + 0xA0);

        e->pos = vu0_add_xyz(base, load_point(offset));
        v = e->pos;
        e->pos = vu0_add_xyz(v, velocity);
        v = e->pos;
        vec_unpack((f32 *)offset, vu0_sub_xyz(v, base));
    } else {
        e->pos = vu0_add_xyz(e->pos, v);
    }
    v = e->pos;
    if (outside(v) || timer_tick_short(&e->time)) {
        particle_free(e);
    } else {
        s32 time = e->time;

        if (time < 250) {
            e->color = color_mix_pal(e->color & 0xFFFFFF, e->color, (f32)(time - 1) / (f32)time);
        }
    }
}
