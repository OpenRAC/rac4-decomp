/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct Hero Hero;

typedef struct {
    u8 pad00[0x34];
    void (*f34)(Hero *);
    u8 pad38[0x3C - 0x38];
    s32 (*set_state)(Hero *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*f4C)(Hero *);
} HeroMethods;

typedef struct {
    u8 pad00[0xBC];
    s16 kind;
} Moby;

struct Hero {
    u8 pad0000[0x14];
    HeroMethods *ops;
    u8 pad0018[0x20 - 0x18];
    vu0_q basis[4];
    vu0_q inverse[4];
    vu0_q position;
    f32 angle[4];
    u8 pad00C0[0xF0 - 0xC0];
    vu0_q middle;
    u8 pad0100[0x110 - 0x100];
    vu0_q last_position;
    u8 pad0120[0x1E0 - 0x120];
    vu0_q hit_position;
    u8 pad01F0[0x210 - 0x1F0];
    s32 f210;
    u8 pad0214[0x226 - 0x214];
    u8 f226;
    u8 pad0227[0x5F4 - 0x227];
    s16 strafe_held;
    u8 pad05F6[0x25CC - 0x5F6];
    s32 state;
    u8 pad25D0[0x25D8 - 0x25D0];
    s32 previous_state;
    u8 pad25DC[0x2659 - 0x25DC];
    u8 gravity_mode;
    u8 pad265A[0x266D - 0x265A];
    u8 local;
    u8 pad266E[0x2672 - 0x266E];
    u8 probes_disabled;
    u8 pad2673[0x28F0 - 0x2673];
    f32 yaw[32];
    u8 pad2970[0x2C70 - 0x2970];
    s32 yaw_index;
    s32 yaw_count;
    u8 pad2C78[0x2E20 - 0x2C78];
    s32 f2E20;
    u8 pad2E24[0x2EF0 - 0x2E24];
    void *moby;
    s32 vehicle;
    u8 pad2EF8[0x2FCB - 0x2EF8];
    u8 pushed;
};

typedef struct {
    u8 pad00[0x18];
    Moby *moby;
} Coll;

extern void func_L00_005F4640(void);
extern void func_L00_005F4638(void);
extern void hero_moby_collision_restore(s32);
extern void hero_moby_collision_suspend(s32);
extern s32 hero_get_gravity_mode(Hero *);
extern void hero_update_vertical_speed(Hero *);
extern void hero_position_history_push(Hero *);
extern void hero_update_coll_capsule(Hero *, s32);
extern void hero_probe_surroundings(Hero *);
extern void hero_update_upkeep(Hero *);
extern s32 hero_can_start_state(Hero *, s32, s32);
extern s32 coll_line_if_near(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 moby_is_crate(Moby *);
extern void moby_damage_queue_hit_default_direction(Moby *, void *, s32, f32, vu0_q);
extern void mine_explode(Moby *, Hero *, s32);
extern s32 is_multiplayer;
extern u8 remote_hero_update_throttle;
extern Coll collision_hit;

/* Builds the hero's three rotation rows from three Euler angles. */
static __inline__ void euler_basis(Hero *hero, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    hero->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    hero->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    hero->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}



/* Sets the matrix's fourth row to (0, 0, 0, 1). */
static __inline__ void store_axis(vu0_q *m) {
    m[3] = vu0_vf0;
}

/* Sets the hero's inverse matrix to the identity. */
static __inline__ void identity(Hero *hero) {
    vu0_q w, z, y, x;

    w = vu0_vf0;
    hero->inverse[3] = w;
    z = vu0_rotate_lanes(w);
    hero->inverse[2] = z;
    y = vu0_rotate_lanes(z);
    hero->inverse[1] = y;
    x = vu0_rotate_lanes(y);
    hero->inverse[0] = x;
}

/* Updates one hero for a frame: runs his state, keeps his trail of turns, rebuilds his matrix and its inverse,
 * and kills a hero of this machine whose way since the last frame goes through a wall. */
void hero_update(Hero *hero) {
    vu0_q old_middle;

    func_L00_005F4640();
    if (hero->local != 0) {
        hero_moby_collision_restore(hero->ops->f4C(hero));
    }
    if (is_multiplayer != 1 || remote_hero_update_throttle == 0 || hero->probes_disabled == 0) {
        hero->last_position = hero->position;
    }
    if (hero->state == 0x10) {
        hero->strafe_held = 0;
    }
    hero->gravity_mode = hero_get_gravity_mode(hero);
    hero->f210 = 0;
    if (is_multiplayer != 1 || remote_hero_update_throttle == 0 || hero->probes_disabled == 0 || hero->state == 0x14 || hero->state == 0x13 || hero->state == 0x91) {
        hero->ops->f34(hero);
    } else if (hero->state == 7 || hero->state == 0x83 || hero->state == 0x12 || hero->state == 0x69 ||
               hero->state == 0x38 || hero->state == 9 || hero->state == 0x70 || hero->state == 0xA ||
               hero->state == 0x10 || hero->state == 0x1B || hero->state == 0x11 || hero->state == 0xD ||
               hero->state == 0xE || hero->state == 0xB || hero->state == 0xC || hero->state == 0xF ||
               hero->state == 0x67) {
        hero_update_vertical_speed(hero);
    }
    if (hero->local != 0) {
        old_middle = hero->middle;
    }
    hero->yaw[hero->yaw_index] = hero->angle[2];
    hero->yaw_index = (hero->yaw_index + 1) % 32;
    hero->yaw_count = MIN(hero->yaw_count + 1, 32);
    hero_position_history_push(hero);
    euler_basis(hero, hero->angle);
    store_axis(hero->basis);
    identity(hero);
    vu0_transpose_unit(hero->inverse, hero->basis);
    hero_update_coll_capsule(hero, 0);
    hero_probe_surroundings(hero);
    hero_update_upkeep(hero);
    if (hero->local != 0) {
        if ((hero->f226 != 0 || hero->pushed != 0) && hero->vehicle == 0 && hero_can_start_state(hero, 0, 0) != 0 &&
            hero->previous_state != 0x98 && coll_line_if_near(&old_middle, &hero->middle, 2, hero->moby, 0) != 0) {
            if (collision_hit.moby != 0 && (moby_is_crate(collision_hit.moby) != 0 || collision_hit.moby->kind == 0x2554 ||
                                         collision_hit.moby->kind == 0x2555 || collision_hit.moby->kind == 0x2556 ||
                                         collision_hit.moby->kind == 0x2557)) {
                moby_damage_queue_hit_default_direction(collision_hit.moby, hero->moby, 1, 50.0f, hero->hit_position);
            } else if (collision_hit.moby != 0 && collision_hit.moby->kind == 0x1099) {
                mine_explode(collision_hit.moby, hero, 0);
            } else if (is_multiplayer == 1 || collision_hit.moby == 0) {
                hero->f2E20 = 0;
                hero->ops->set_state(hero, 0x76, 0, 0, 0);
                hero->ops->set_state(hero, 0x39, 1, 1, 1);
            }
        }
        hero_moby_collision_suspend(hero->ops->f4C(hero));
    }
    func_L00_005F4638();
}
