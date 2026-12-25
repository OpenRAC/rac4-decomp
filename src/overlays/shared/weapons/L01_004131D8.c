/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

struct Moby;

/* Anything that can be aimed at; the kind sits in some bits of the flags. */
typedef struct Object {
    u32 flags;
    u8 pad004[0x10 - 4];
    s32 f10;
    struct ObjectMethods *methods;
} Object;

typedef struct ObjectMethods {
    u8 pad00[0x10];
    struct Moby *(*moby_of)(Object *);
} ObjectMethods;

/* A hero. */
typedef struct {
    u8 pad0000[0x25CC];
    s32 f25CC;
    u8 pad25D0[0x2660 - 0x25D0];
    u8 f2660;
    u8 pad2661[0x266D - 0x2661];
    u8 remote;
    u8 pad266E[0x26E4 - 0x266E];
    u8 *f26E4;
    u8 pad26E8[0x2EFC - 0x26E8];
    vu0_q *f2EFC;
    void *f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 f2F10;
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
    s32 f28;
    u8 pad2C[0x30 - 0x2C];
    struct Moby *target;
    u8 pad34[0x50 - 0x34];
    vu0_q way;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[4];
} Moby;

typedef struct {
    u8 pad00[0x14];
    f32 f14;
} Health;

/* How often each hero has used each weapon. */
typedef struct {
    u8 pad000[0x210];
    u16 used[8][9];
} Counts;

extern s32 D_0021E824[1];
extern u32 D_00220620;
extern u32 D_00220628;
extern s32 D_00220630;
extern Counts D_0038EAC0;
extern u8 D_003A5248[];

extern s32 func_00438D38(void *, void *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern Health *func_00476690(Moby *);
extern Object *guber_find_by_id(s32);
extern void func_005165F8(Hero *, s32);
extern void func_005241C0(Hero *, vu0_q *, vu0_q *, f32);
extern f32 func_00524B88(Hero *, vu0_q *);
extern s32 func_00546940(s32);
extern void omega_mod_unlock(u8 *, s32, s32, s32);
extern s32 omega_mod_allows_weapon(s32, s32);
extern s32 func_0054A7E0(u8 *, s32);
extern vu0_q func_L01_00410AB0(Moby *, Object *);
extern s32 func_L01_00412538(Moby *, vu0_q *);
extern void func_L01_00412C40(Moby *, vu0_q, vu0_q, Moby *, s32);
extern vu0_q func_L01_00413108(Object *, Object *, vu0_q, vu0_q, f32);

/* An object if it is of a kind. */
static __inline__ Object *of_kind(Object *object, u32 kind) {
    if (object != NULL && (object->flags & D_00220628) >> D_00220620 == kind) {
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
    return hero != NULL && hero->f25CC == 0x1D;
}

/* Fires a weapon: finds the way of the shot, by the target or by the message of another machine, and makes the shot. */
void func_L01_004131D8(Moby *moby, Hero *hero, Shot *shot) {
    Vars *vars = moby->vars;
    vu0_q muzzle;
    vu0_q from;
    vu0_q back;
    vu0_q ahead;
    vu0_q aim;
    vu0_q off;
    vu0_q behind;
    vu0_q straight;
    vu0_q *axes;
    Object *object;
    Object *man;
    Object *thing;
    Moby *target;
    s32 homing;

    func_005165F8(hero, -1);
    moby_set_anim(moby, 2, 0, 0.0f);
    vars->f28 = func_00438D38(D_003A5248, hero->f2F00);
    D_0038EAC0.used[hero->f2F10][func_00546940(5)]++;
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
        from = *hero->f2EFC;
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
        if (D_0021E824[0] == 1) {
            u8 level = shot->level / 10u;

            if (level != 0 && func_0054A7E0(hero->f26E4, 5) != level && omega_mod_allows_weapon(5, level)) {
                omega_mod_unlock(hero->f26E4, level, -1, 5);
            }
        }
        if ((shot->flags & 0x80) && !func_L01_00412538(moby, &from)) {
            placed = 1;
            from = vector(&shot->from);
        }
        if ((u8)out_of_reach(target, far)) {
            if (hero->f2660) {
                back = moby->basis[1];
                vu0_normalize(&back);
                vars->way = vu0_scale_xyz(back, vu0_const_x(0xBF800000));
            } else {
                vars->way = vector(&shot->way);
                if (shot->flags & 0x40) {
                    if (target != NULL && shot->target != D_00220630) {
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
                aim = func_L01_00410AB0(target, man);
            }
            if (!placed && coll_test_line(&from, &aim, 2, 0, 0)) {
                off = vu0_sub_xyz(vector_xy(&shot->from), from);
                func_005241C0(hero, &from, &from, -func_00524B88(hero, &off));
            }
            vars->way = func_L01_00413108(man, thing, from, aim, far);
            axes = moby->basis;
            if (dot(vars->way, axes[1]) > 0.4f) {
                moby_joint_world_position(moby, 0, &from);
                behind = axes[1];
                vu0_normalize(&behind);
                vars->way = vu0_scale_xyz(behind, vu0_const_x(0xBF800000));
            }
        }
    } else {
        Health *health;
        s32 bits;

        target = vars->target;
        if (D_0021E824[0] != 1 && !IS_GONE(target) && (health = func_00476690(target)) != NULL) {
            straight = vu0_sub_xyz(vu0_add_xyz(target->position, vu0_scale_xyz(target->basis[2], vu0_load_x(health->f14))), from);
            vu0_normalize(&straight);
            vars->way = straight;
        } else {
            vars->way = vector(&shot->way);
        }
        bits = shot->flags & 0x40;
        homing = bits != 0;
    }
    func_L01_00412C40(moby, from, muzzle, target, homing);
}
