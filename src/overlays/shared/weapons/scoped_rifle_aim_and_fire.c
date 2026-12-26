/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

struct Moby;

/* Anything that can be aimed at; the kind sits in some bits of the flags. */
typedef struct AimObject {
    u32 flags;
    u8 pad004[0x10 - 4];
    s32 f10;
    struct ObjectMethods *methods;
} AimObject;

typedef struct ObjectMethods {
    u8 pad00[0x10];
    struct Moby *(*moby_of)(AimObject *);
} ObjectMethods;

/* A hero. */
typedef struct {
    u8 pad0000[0x25CC];
    s32 state;
    u8 pad25D0[0x2660 - 0x25D0];
    u8 weapon_lowered;
    u8 pad2661[0x266D - 0x2661];
    u8 remote;
    u8 pad266E[0x26E4 - 0x266E];
    u8 *inventory;
    u8 pad26E8[0x2EFC - 0x26E8];
    vu0_q *view_camera;
    void *pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 player_index;
} Hero;

/* Three words of a message. */
typedef struct {
    f32 x, y, z;
} Point;

/* A shot as it is sent between the machines. */
typedef struct {
    u8 pad00[0x26];
    u8 flags;
    u8 pad27;
    u8 level;
    u8 pad29[0x30 - 0x29];
    s32 target;
    Point from;
    Point way;
} Shot;

/* What the weapon keeps for itself. */
typedef struct {
    u8 pad00[0x28];
    s32 rumble_handle;
    u8 pad2C[0x30 - 0x2C];
    struct Moby *target;
    u8 pad34[0x50 - 0x34];
    vu0_q way;
} RifleAimVars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    RifleAimVars *vars;
    u8 padB0[0x10];
    vu0_q basis[4];
} Moby;

typedef struct {
    u8 pad00[0x14];
    f32 aim_height;
} TargetAimInfo;

/* How often each hero has used each weapon. */
typedef struct {
    u8 pad000[0x210];
    u16 used[8][9];
} Counts;

extern s32 multiplayer_match_mode[1];
extern u32 guber_uid_type_shift;
extern u32 guber_uid_type_mask;
extern s32 guber_uid_none;
extern Counts match_state;
extern u8 scoped_rifle_rumble_pattern[];

extern s32 rumble_start(void *, void *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern TargetAimInfo *moby_get_damage_vars(Moby *);
extern AimObject *guber_find_by_id(s32);
extern void hero_equip_item_mobys(Hero *, s32);
extern void hero_apply_gravity(Hero *, vu0_q *, vu0_q *, f32);
extern f32 hero_get_point_height(Hero *, vu0_q *);
extern s32 weapon_get_stat_column(s32);
extern void omega_mod_unlock(u8 *, s32, s32, s32);
extern s32 omega_mod_allows_weapon(s32, s32);
extern s32 weapon_get_omega_mod(u8 *, s32);
extern vu0_q moby_get_target_point(Moby *, AimObject *);
extern s32 position_is_seen_near_player(Moby *, vu0_q *);
extern void scoped_rifle_fire(Moby *, vu0_q, vu0_q, Moby *, s32);
extern vu0_q aim_lead_direction(AimObject *, AimObject *, vu0_q, vu0_q, f32);

/* An object if it is of a kind. */
static __inline__ AimObject *of_kind(AimObject *object, u32 kind) {
    if (object != NULL && (object->flags & guber_uid_type_mask) >> guber_uid_type_shift == kind) {
        return object;
    }
    return NULL;
}

/* Two pairs of words as a quadword. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* A point of a message as a vector. */
static __inline__ vu0_q vector(const Point *p) {
    return join(vu0_load_pair(p->x, p->y), vu0_load_pair(p->z, 0.0f));
}

/* The same, with the upper half loaded last. */
static __inline__ vu0_q vector_xy(const Point *p) {
    return pcpyld_asm(vu0_load_pair(p->z, 0.0f), vu0_load_pair(p->x, p->y));
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(way, way), vu0_ones()), saved));
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Is an object gone or as good as gone. */
#define IS_GONE(moby) ((moby) == NULL || (moby)->state == 0xFE || (moby)->state == 0xFD)

/* Is there nothing to hit in reach. */
static __inline__ s32 out_of_reach(Moby *target, f32 far) {
    s32 out = 0;

    if (target == NULL || target->state == 0xFE || target->state == 0xFD || far > 207.0f) {
        out = 1;
    }
    return out;
}

/* Does the hero look through the weapon's sight. */
static __inline__ s32 is_sighting(Hero *hero) {
    return hero != NULL && hero->state == 0x1D;
}

/* Fires a weapon: finds the way of the shot, by the target or by the message of another machine, and makes the shot. */
void scoped_rifle_aim_and_fire(Moby *moby, Hero *hero, Shot *shot) {
    RifleAimVars *vars = moby->vars;
    vu0_q muzzle;
    vu0_q from;
    vu0_q back;
    vu0_q ahead;
    vu0_q aim;
    vu0_q off;
    vu0_q behind;
    vu0_q straight;
    vu0_q *axes;
    AimObject *object;
    AimObject *man;
    AimObject *thing;
    Moby *target;
    s32 homing;

    hero_equip_item_mobys(hero, -1);
    moby_set_anim(moby, 2, 0, 0.0f);
    vars->rumble_handle = rumble_start(scoped_rifle_rumble_pattern, hero->pad);
    match_state.used[hero->player_index][weapon_get_stat_column(5)]++;
    object = guber_find_by_id(shot->target);
    if (object != NULL) {
        target = object->methods->moby_of(object);
    } else {
        target = NULL;
    }
    man = of_kind(object, 0);
    thing = of_kind(object, 2);
    moby_joint_world_position(moby, 0, &muzzle);
    if ((u8)is_sighting(hero)) {
        from = *hero->view_camera;
        from = vu0_set_z(from, vu0_float_x(vec_z(from) - 0.123f));
    } else {
        moby_joint_world_position(moby, 0, &from);
    }
    homing = 0;
    if (hero->remote == 0) {
        f32 far = 0.0f;
        s32 placed = 0;

        if (target != NULL) {
            far = distance(from, target->position);
        }
        if (!(shot->flags & 0x40) || target != NULL) {
            homing = 1;
        }
        if (multiplayer_match_mode[0] == 1) {
            u8 level = shot->level / 10u;

            if (level != 0 && weapon_get_omega_mod(hero->inventory, 5) != level && omega_mod_allows_weapon(5, level)) {
                omega_mod_unlock(hero->inventory, level, -1, 5);
            }
        }
        if ((shot->flags & 0x80) && !position_is_seen_near_player(moby, &from)) {
            placed = 1;
            from = vector(&shot->from);
        }
        if ((u8)out_of_reach(target, far)) {
            if (hero->weapon_lowered) {
                back = moby->basis[1];
                vu0_normalize(&back);
                vars->way = vu0_scale_xyz(back, vu0_const_x(0xBF800000));
            } else {
                vars->way = vector(&shot->way);
                if (shot->flags & 0x40) {
                    if (target != NULL && shot->target != guber_uid_none) {
                        vars->way = vu0_add_xyz(vars->way, target->position);
                    }
                    ahead = vu0_sub_xyz(vars->way, from);
                    vu0_normalize(&ahead);
                    vars->way = ahead;
                }
            }
        } else {
            if (shot->flags & 0x40) {
                aim = vu0_add_xyz(target->position, vector(&shot->way));
            } else {
                aim = moby_get_target_point(target, man);
            }
            if (!placed && coll_test_line(&from, &aim, 2, 0, 0)) {
                off = vu0_sub_xyz(vector_xy(&shot->from), from);
                hero_apply_gravity(hero, &from, &from, -hero_get_point_height(hero, &off));
            }
            vars->way = aim_lead_direction(man, thing, from, aim, far);
            axes = moby->basis;
            if (dot(vars->way, axes[1]) > 0.4f) {
                moby_joint_world_position(moby, 0, &from);
                behind = axes[1];
                vu0_normalize(&behind);
                vars->way = vu0_scale_xyz(behind, vu0_const_x(0xBF800000));
            }
        }
    } else {
        TargetAimInfo *health;
        s32 bits;

        target = vars->target;
        if (multiplayer_match_mode[0] != 1 && !IS_GONE(target) && (health = moby_get_damage_vars(target)) != NULL) {
            straight = vu0_sub_xyz(vu0_add_xyz(target->position, vu0_scale_xyz(target->basis[2], vu0_load_x(health->aim_height))), from);
            vu0_normalize(&straight);
            vars->way = straight;
        } else {
            vars->way = vector(&shot->way);
        }
        bits = shot->flags & 0x40;
        homing = bits != 0;
    }
    scoped_rifle_fire(moby, from, muzzle, target, homing);
}
