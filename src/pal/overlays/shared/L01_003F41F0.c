/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x26E4];
    s32 inventory;
    u8 pad26E8[0x2F10 - 0x26E8];
    s32 index;
} Player;

typedef struct {
    vu0_q direction, bounce;
    u8 pad20[4];
    f32 damage;
    s32 flags;
    u8 pad2C[4];
    Player *owner;
    u8 state, still;
    u8 pad36[4];
    u8 landed, bounces;
    f32 push;
    u8 pad40[0x10];
    vu0_q contact, last, start;
    s32 step;
    u8 pad84[0x90 - 0x84];
    s32 count;
    s32 hit_player;
    Moby *skip;
} Vars;

typedef struct {
    u8 pad00[0x46];
    u8 kind;
} MobyClass;

struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[4];
    MobyClass *class;
    u8 pad28[4];
    u8 surface;
    u8 pad2D[0xAC - 0x2D];
    Vars *vars;
    u8 padB0[8];
    Moby *parent;
    u16 kind;
};

typedef struct {
    vu0_q direction;
    void *source;
    s32 flags;
    u8 b18, level;
    u16 kind;
    f32 damage;
    s32 pad20[4];
} Damage;

typedef struct {
    u8 pad00[0x2F];
    u8 level;
} Item;

typedef struct {
    s32 pad0[6];
    f32 f18;
    s32 pad1C[7];
} Level;

typedef struct {
    u8 pad000[0x104];
    s32 hits[20];
    s32 misses[20];
    u8 pad1A4[0x2A0 - 0x1A4];
} Stats;

extern Stats D_0020B500[];
extern s32 D_0021EE54;
f32 D_L01_00220A40 = 0.4f;
/* What the last trace hit. */
typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[0x34];
} Hit;

extern Hit D_00239840;

extern vu0_q func_004FF150__pal(vu0_q, vu0_q);
extern vu0_q func_L01_003F3C30(Moby *, vu0_q);
extern void func_L01_003F2038(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern void func_00474B88(Damage *, Moby *, s32, vu0_q, f32);
extern Item *func_0054A290__pal(s32, s32);
extern s32 func_0054BD48(s32, s32);
extern s32 func_0054BCF0(s32, s32, s32);
extern void func_00474D60(Moby *, Damage *);
extern void func_004E2F98(s32, s32, Moby *, s32);
extern Level *func_L00_007051E8(s32);
extern s32 func_L01_003EF2F8(vu0_q *, f32, f32, s32, Moby *, Moby *);
extern s32 func_L00_005A81B0(vu0_q *, f32, s32, Moby *, Damage *);

/* Whether a shot may hit something: anything but the moby that fired it. */
static __inline__ s32 is_hit(Moby *moby, Moby *target) {
    s32 hit = 0;

    if (target == 0 || target != moby->parent) {
        hit = 1;
    }
    return hit;
}

/* The kind of a moby's class, 0 without a class. */
static __inline__ s32 class_kind(Moby *moby) {
    s32 kind = 0;

    if (moby != 0 && moby->class != 0) {
        kind = moby->class->kind;
    }
    return kind;
}

/* Counts a hit or a miss of the second weapon for one of the first two players. */
static __inline__ void count_hit(s32 index, s32 weapon) {
    if (index < 2) {
        D_0020B500[index].hits[weapon]++;
    }
}

static __inline__ void count_miss(s32 index, s32 weapon) {
    if (index < 2) {
        D_0020B500[index].misses[weapon]++;
    }
}

/* The sound of a shot on something that has none of its own. */
static __inline__ void impact_sound(Moby *moby) {
    if (D_00239840.moby == 0 || D_00239840.moby->surface == 0xFF) {
        func_004E2F98(0, 0, moby, 0x1095);
    }
}

/* A shot reaches a point: it bounces off the ground while it may, otherwise it hurts what it hit, with the
 * damage and the blast of its owner's upgrades. */
void func_L01_003F41F0(Moby *moby, vu0_q point, Moby *target, f32 size) {
    Vars *vars = moby->vars;

    if (!(u8)is_hit(moby, target)) {
        return;
    }
    if (vars->bounces != 0 && target == 0) {
        vars->count++;
        vars->bounces++;
        vars->direction = func_004FF150__pal(vars->direction, vars->bounce);
        moby->pos = vu0_add_xyz(vars->contact, vu0_scale_xyz(vars->bounce, vu0_const_x(0x3C23D70A)));
        vars->direction = func_L01_003F3C30(moby, vars->direction);
        vars->start = moby->pos;
        vars->last = moby->pos;
        vars->state = (vars->step * 5 + 2) / 6 + 10;
        vars->still = 0;
        func_L01_003F2038(moby);
    } else if (vars->landed == 0) {
        Damage damage;
        vu0_q push;
        s32 power, blast;

        moby->pos = point;
        func_00474368(moby, 1, -1);
        push = vu0_scale_xyz(vars->direction, vu0_load_x(vars->push));
        push = vu0_scale_xyz(push, vu0_const_x(0x3F000000));
        push = vu0_set_w(push, vu0_w_bits(0x45AFDF66));
        func_00474B88(&damage, moby, vars->flags, push, vars->damage);
        damage.b18 = 0;
        damage.level = func_0054A290__pal(2, 0)->level;
        damage.kind = moby->kind;
        if (func_0054BD48(vars->owner->inventory, 2) == 3) {
            damage.flags |= 0x800000;
        }
        if (func_0054BD48(vars->owner->inventory, 2) == 7) {
            damage.flags |= 0x80;
        }
        if (func_0054BD48(vars->owner->inventory, 2) == 8) {
            damage.flags |= 0x40;
        }
        if (func_0054BD48(vars->owner->inventory, 2) == 6) {
            damage.flags |= 0x100;
        }
        if (func_0054BD48(vars->owner->inventory, 2) == 5) {
            damage.flags |= 0x400;
        }
        power = func_0054BCF0(vars->owner->inventory, 2, 4);
        if (power > 0) {
            damage.flags |= 0x20;
            damage.level += power;
            damage.direction = vu0_scale_xyz(damage.direction, vu0_float_x(power * D_L01_00220A40 + 1.0f));
        }
        vars->hit_player = 0;
        if (target != 0 && target != vars->skip) {
            s32 kind = class_kind(target);

            if (kind == 5 || kind == 9 || kind == 0x16) {
                vars->hit_player = 1;
            }
            if (D_0021EE54 != 1) {
                count_hit(vars->owner->index, 2);
            }
            func_00474D60(target, &damage);
            impact_sound(moby);
        }
        blast = func_0054BCF0(vars->owner->inventory, 2, 5);
        if (blast > 0) {
            Level level = *func_L00_007051E8(5);

            func_L01_003EF2F8(&point, size + level.f18 * blast, damage.damage * 0.5f, damage.flags, moby, target);
        } else if (target == 0) {
            if (D_0021EE54 != 1) {
                count_miss(vars->owner->index, 2);
            }
            func_L00_005A81B0(&point, size, 1, vars->skip, &damage);
            impact_sound(moby);
        }
        if (vars->hit_player != 0) {
            vars->skip = D_00239840.moby;
        }
    }
}
