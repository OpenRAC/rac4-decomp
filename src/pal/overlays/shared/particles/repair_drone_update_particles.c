/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    s32 f0;
    Moby *owner;
    s32 f8[2];
} Link;

typedef struct {
    u8 pad00[4];
    s32 color;
    u8 angle;
    u8 pad09[3];
    f32 range;
    vu0_q position;
    Link link;
    f32 velocity[3];
    u8 pad3C[2];
    s16 f3E;
} Particle;

typedef struct {
    u8 pad00[0x1C];
    s32 f1C;
    Particle *particles[8];
} RepairDroneVars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    RepairDroneVars *vars;
    u8 padB0[8];
    Moby *parent;
};

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
} Player;

typedef struct {
    vu0_q position;
    u8 pad10[0x460];
} View;

extern Player *hero_pointers_pal[];
extern View cameras[];
extern s32 current_view;
extern s32 D_002202CC;
extern s32 D_00221318;

extern s32 rand_below_pal(s32);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern void platform_get_point_delta(Moby *, s32, vu0_q *, vu0_q *);
extern void repair_drone_get_orbit_position(Moby *, vu0_q *, s32);
extern void repair_drone_draw(Moby *);
extern Particle *particle_type_62_spawn(vu0_q *, s32, s32, s32);

/* The square of the distance between two points, seen from above. */
static __inline__ f32 distance2_xy(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q v = vu0_sub_xyz(a, b);

    v = vu0_sum_xy(vu0_mul(v, v));
    saved[0] = v;
    return vu0_read_x(v);
}

/* The distance between two points, seen from above. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q v = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The square of the distance from a moby to the nearest player, seen from above. */
static __inline__ f32 nearest_player(const Moby *moby) {
    f32 best = 10000.0f;
    Player *player;
    s32 i;

    for (i = 0, player = hero_pointers_pal[0]; i < 10; player = hero_pointers_pal[++i]) {
        if (player != NULL) {
            f32 d = distance2_xy(player->position, moby->position);

            if (d < best) {
                best = d;
            }
        }
    }
    return best;
}

/* x, kept between low and high. */
static __inline__ f32 clamp(f32 x, f32 low, f32 high) {
    x = x > high ? high : x;
    return x < low ? low : x;
}

/* How near a distance is: 1 up to start, 0 from end on. */
static __inline__ f32 nearness(f32 distance, f32 start, f32 end) {
    return clamp(1.0f - (distance - start) / (end - start), 0.0f, 1.0f);
}

/* A count of 60 Hz frames as 50 Hz frames, rounded; whole is 6. It is an argument because -ffast-math makes a
   multiplication of a constant divisor. */
static __inline__ f32 to_frames(f32 n, f32 whole) {
    return (n * 5.0f + 2.0f) / whole;
}

/* Moves a point back. */
static __inline__ void move_back(vu0_q *place, vu0_q step) {
    *place = vu0_sub_xyz(*place, step);
}

/* The moby that a shield belongs to: itself in state 2, else its parent. */
static __inline__ Moby *owner_of(Moby *moby) {
    if (moby->state == 2) {
        return moby;
    }
    return moby->parent;
}

/* The push that a moby gets: from its parent while it is in one state, else from another moby if there is one. */
static __inline__ void get_push(Moby *moby, RepairDroneVars *vars, vu0_q *push) {
    *push = 0;
    if (moby->state == 1) {
        platform_get_point_delta(moby, (s32)moby->parent, &moby->position, push);
    } else if (vars->f1C != 0) {
        platform_get_point_delta(moby, vars->f1C, &moby->position, push);
    }
}

/* Sends a new particle away from the moby that the shield belongs to. */
static __inline__ void start(Particle *p, Moby *moby) {
    Link *link = &p->link;
    Moby *owner = owner_of(moby);

    link->owner = owner;
    vec_unpack(p->velocity, vu0_sub_xyz(vu0_from_quad(p->position), owner->position));
    p->color = 0x40808080;
    p->range = 10000.0f;
}

/* Moves the eight particles that circle a moby and leaves a trail behind each, longer the closer the camera is. Far from
   every player they wait at the moby. */
void repair_drone_update_particles(Moby *moby) {
    RepairDroneVars *vars = moby->vars;
    s32 near = 1;

    if (nearest_player(moby) < 1024.0f) {
        Particle **slot;
        s32 i;

        callback_list_append_pal(&D_00221318, repair_drone_draw, moby);
        for (i = 0, slot = vars->particles; i < 8; i++, slot++) {
            vu0_q place, offset;

            repair_drone_get_orbit_position(moby, &place, i);
            get_push(moby, vars, &offset);
            place = vu0_add_xyz(place, offset);
            if (*slot == NULL) {
                *slot = particle_type_62_spawn(&place, 0, 1, 0);
                if (*slot != NULL) {
                    (*slot)->f3E = 0;
                    (*slot)->range = 60000.0f;
                    (*slot)->color = 0x40808080;
                }
            } else {
                vec_unpack((*slot)->velocity, vu0_sub_apart_xyz(place, (*slot)->position));
                (*slot)->position = place;
                (*slot)->angle += 5;
            }
        }
    } else {
        s32 i;

        near = 0;
        if (D_002202CC != 0 || vars->f1C != 0) {
            for (i = 0; i < 8; i++) {
                if (vars->particles[i] != NULL) {
                    vars->particles[i]->position = moby->position;
                }
            }
        }
    }
    if (near) {
        f32 ratio = nearness(distance_xy(moby->position, cameras[current_view].position), 10.0f, 20.0f);
        s32 count = to_frames(ratio * 20.0f + 5.0f, 6.0f);
        s32 i;

        for (i = 0; i < 8; i++) {
            Particle *p;
            vu0_q at;

            if (vars->particles[i] == NULL) {
                continue;
            }
            at = vars->particles[i]->position;
            p = particle_type_62_spawn(&at, count, 2, 0);
            if (p != NULL) {
                start(p, moby);
            }
            if (moby->state == 3 || moby->state == 4) {
                const f32 *v = vars->particles[i]->velocity;

                move_back(&at, vu0_scale_lit(vu0_join(vu0_load_pair(v[0], v[1]), vu0_load_pair(v[2], 0)), -0.5f));
                p = particle_type_62_spawn(&at, count - rand_below_pal(2), 2, 0);
                if (p != NULL) {
                    start(p, moby);
                }
            }
        }
    }
}
