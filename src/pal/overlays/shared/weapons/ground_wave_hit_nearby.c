/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2E40];
    struct Moby *moby;
    u8 pad2EF4[0x1C];
    s32 target;
    s32 owner;
} Player;

typedef struct {
    u8 pad0[0x1C];
    Player *player;
} Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x30];
    vu0_q velocity;
} Moby;

typedef struct {
    u8 pad0[0x14];
    f32 speed;
} Body;

extern Player *hero_pointers_pal[];
extern Moby *sphere_hit_mobys[];
extern void player_mobys_restore_collision_except(s32);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, vu0_q *, f32);
extern void player_mobys_clear_collision(void);
extern Body *moby_get_damage_vars_pal(Moby *);
extern void ground_wave_build_damage(Moby *, vu0_q, u8 *);
extern void moby_damage_queue(Moby *, u8 *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ s32 target_owner(s32 target) {
    if (target >= 0) {
        Player *player = hero_pointers_pal[target];

        target = player != 0 ? player->owner : -1;
    } else {
        target = -1;
    }
    return target;
}

/* Hits every object within 3 units, except the player's own, with a push away from the player. */
void ground_wave_hit_nearby(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q *position = &moby->position;
    s32 count, i;
    u8 event[0x30];

    player_mobys_restore_collision_except(target_owner(vars->player->target));
    count = coll_test_sphere(position, 0x1000, moby, 0, 3.0f);
    player_mobys_clear_collision();
    for (i = 0; i < count; i++) {
        Moby *hit = sphere_hit_mobys[i];

        if (hit != vars->player->moby) {
            vu0_q way = unit_of(vu0_sub_xyz(hit->position, vars->player->position));
            Body *body = moby_get_damage_vars_pal(hit);

            if (body != 0) {
                vu0_resize_copy(hit->velocity, body->speed);
            }
            ground_wave_build_damage(moby, vu0_resize_copy(vu0_from_quad(way), 0.10000001f), event);
            moby_damage_queue(hit, event);
        }
    }
}
