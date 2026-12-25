/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct Moby Moby;
typedef struct Vars Vars;

typedef struct {
    u8 pad00[0x10];
    s32 f10;
    u8 pad14[0x46 - 0x14];
    u8 f46;
} Class;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x24 - 0x21];
    Class *class;
    u8 pad28[0x34 - 0x28];
    u16 flags;
    u8 pad36[0x6A - 0x36];
    u16 age;
    u8 pad6C[0x98 - 0x6C];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *vars;
    u8 padB0[0xB8 - 0xB0];
    Moby *parent;
    s16 kind;
    u8 padBE[0xF0 - 0xBE];
    f32 fF0;
    f32 fF4;
};

typedef struct {
    u8 pad0[0x26E4];
    s32 f26E4;
    u8 pad26E8[0x2F10 - 0x26E8];
    s32 f2F10;
    s32 f2F14;
    u8 pad2F18[0x2FB0 - 0x2F18];
    f32 f2FB0;
} Hero;

struct Vars {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    Moby *target;
    Moby *part;
    u8 pad38[0x40 - 0x38];
    vu0_q velocity;
    f32 f50;
    f32 f54;
    u8 pad58[0x60 - 0x58];
    vu0_q start;
    vu0_q normal;
    vu0_q up;
    Hero *hero;
    Moby *shooter;
    u8 pad98;
    u8 hit;
    u8 pad9A[2];
    s32 life;
    s32 padA0;
    s32 fA4;
    s32 fA8;
    s32 count;
    s32 fB0;
};

typedef struct {
    vu0_q start;
    vu0_q end;
    vu0_q velocity;
    Moby *moby;
    s32 *options;
    s32 mode;
    f32 radius;
    f32 f40;
    f32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 material;
    s32 f58;
    f32 f5C;
} Sweep;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x5C - 8];
    Moby *f5C;
} Motion;

typedef struct {
    u8 pad0[0x26];
    s16 f26;
    f32 f28;
    f32 f2C;
    s32 pad30[2];
} Entry;

typedef struct {
    u32 f0;
} Guber;

typedef struct {
    void (*f0)(s32);
} Hook;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
} Hit;

extern s32 D_0021EE54;
extern u32 D_00220C20;
extern u32 D_00220C28;
extern Hit trace_result;
extern vu0_q D_00239860[];
extern Hero *D_003367B8[];

extern void func_00421958(Moby *, f32, f32);
extern void func_00421E38(Moby *, Vars *, s16, s32, s32, s32, s32);
extern void func_004222C8(Moby *, Vars *, s16, s32, s32);
extern void *func_00429F80(Moby *, Hero *, Vars *, s32, s32);
extern void func_0042BE18(Moby *, f32, f32, s32, vu0_q, s32, s32, s32, s32);
extern Moby *func_0041FC28(vu0_q, vu0_q, vu0_q, Hero *, s32, f32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_00453CE8(s32 *);
extern f32 func_00454328(f32, f32);
extern Hook *func_0046DD08(s32, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern void func_00474E58(Moby *, Moby *, f32, s32, vu0_q, vu0_q);
extern void shadow_blob_add(Moby *, f32, f32);
extern Motion *func_00476ED0(Moby *);
extern s32 *func_00476F70(Moby *);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void func_004EB0F8(vu0_q *, vu0_q *, s32);
extern void func_004EB3C0(Guber *, vu0_q *, vu0_q *);
extern void func_004EF038(s32);
extern void func_004EF188(void);
extern Guber *func_005123A0(Moby *);
extern s16 func_005492C0(s32, s32);
extern s16 func_0054BD48(s32, s32);
extern Entry *func_L00_00705200(s32);
extern Moby *func_L01_003E7AA8(vu0_q *, vu0_q *, s32, Hero *, vu0_q *, s32, s32, s32, s32);
extern Moby *func_L01_003EA5A0(vu0_q *, vu0_q *, s32, Hero *, vu0_q *, s32, s32, s32, s32);
extern void func_L01_0040FDF0(Moby *);
extern s32 func_L01_0040FE28(Sweep *, Moby *);
extern void func_L01_0040FE70(Moby *);
extern s32 func_L01_0063B9D8(Sweep *, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The same for a vector in memory. */
static __inline__ vu0_q unit_at(const vu0_q *v) {
    vu0_q r = *v;

    vu0_normalize(&r);
    return r;
}

/* The record of a moby, if it is one of a player. */
static __inline__ Guber *guber_of(Moby *moby) {
    Guber *object = func_005123A0(moby);
    Guber *player = 0;

    if (object != 0) {
        player = ((object->f0 & D_00220C28) >> D_00220C20) == 0 ? object : 0;
    }
    return player;
}

static __inline__ s32 owner_of(s32 index) {
    if (index >= 0 && D_003367B8[index] != 0) {
        index = D_003367B8[index]->f2F14;
    } else {
        index = -1;
    }
    return index;
}

static __inline__ s32 is_pod(Moby *m) {
    s32 r = 0;

    if (m != 0 && m->state != 0xFE && m->state != 0xFD && (m->kind == 0x186D || m->kind == 0x10A9)) {
        r = 1;
    }
    return (u8)r;
}

static __inline__ s32 in_state(Moby *m, s32 state) {
    return m->state == state;
}

static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 mode, Moby *skip, s32 damage, s32 index) {
    s32 hit;

    func_004EF038(owner_of(index));
    hit = coll_test_line(from, to, mode, skip, damage);
    if (hit != 0) {
        if (is_pod(trace_result.moby) && in_state(trace_result.moby, 3)) {
            func_00474368(trace_result.moby, 4, -1);
        }
    }
    func_004EF188();
    return hit;
}

static __inline__ s32 is_outside(vu0_q p) {
    s32 r = 0;

    if (vec_x(p) < 2.0f || vec_x(p) > 1021.0f || vec_y(p) < 2.0f || vec_y(p) > 1021.0f || vec_z(p) < 2.0f || vec_z(p) > 1021.0f) {
        r = 1;
    }
    return (u8)r;
}

/* Runs a mine or shell: it flies and is swept for a hit (0, 1), sits on the moby it hit (2, 3) and goes off (4). The weapon's
 * mod in slot 7 decides what a hit does: 1 throws off a second object, 2 sticks to the target, 4 makes the blast wider.
 * The flight has a block inside the block of options and sweep: with -fopt-stack GCC gives their stack slots to the entries of
 * the later cases, as on the disc, only when their addresses are passed on from an inner block. */
void func_L01_0040FF18(Moby *moby) {
    Vars *vars = moby->vars;

    switch (moby->state) {
    case 0:
        func_00474368(moby, 1, -1);
        /* fall through */
    case 1:
        func_L01_0040FE70(moby);
        {
            s32 options[5] = { 0, 0x108A, 0x207B, 0x268B, 0x23F7 };
            Sweep sweep;
            {
                vu0_q ahead;
                s32 hidden;
                s32 hit;
                Hook *hook;

                f32 radius = 0.25f;

                sweep.start = vars->start;
                sweep.end = moby->position;
                sweep.velocity = vars->velocity;
                sweep.moby = moby;
                sweep.options = options;
                sweep.mode = 5;
                sweep.radius = radius;
                sweep.f40 = 0.5f;
                sweep.f44 = 1.0f;
                sweep.f48 = 0;
                sweep.f4C = 0;
                sweep.f58 = 0;
                hidden = 0;
                if (vars->shooter->f98 != 0) {
                    vars->shooter->f98 = 0;
                    hidden = 1;
                }
                hook = func_0046DD08(0x260A, 0, 4);
                if (hook) {
                    hook->f0(0);
                }
                hit = func_L01_0063B9D8(&sweep, vars->hero->f2F10);
                vars->hit = hit;
                if (hook) {
                    hook->f0(1);
                }
                if (hidden) {
                    vars->shooter->f98 = vars->shooter->class->f10;
                }
                if (sweep.moby != 0 && sweep.moby == vars->shooter) {
                    if (func_0054BD48(vars->hero->f26E4, 7) == 2) {
                        radius = 2.0f;
                    }
                    sweep.start = vars->start;
                    sweep.end = moby->position;
                    sweep.velocity = vars->velocity;
                    sweep.moby = 0;
                    sweep.options = options;
                    sweep.mode = 2;
                    sweep.radius = radius;
                    sweep.f40 = 0.5f;
                    sweep.f44 = 1.0f;
                    sweep.f48 = 0;
                    sweep.f4C = 0;
                    sweep.f58 = 0;
                } else if (hit) {
                    moby->state = 4;
                }
                if (func_0054BD48(vars->hero->f26E4, 7) == 2) {
                    func_00421958(moby, 0.0f, 1.0f);
                    vars->normal = sweep.start;
                } else {
                    moby->position = sweep.end;
                    vars->velocity = sweep.velocity;
                    vars->normal = sweep.start;
                }
                if (func_L01_0040FE28(&sweep, vars->shooter)) {
                    vu0_q way;
                    vu0_q from;
                    Guber *guber = guber_of(sweep.moby);
                    s32 *shape;

                    if (guber) {
                        func_004EB3C0(guber, &sweep.moby->position, &way);
                    } else {
                        way = vu0_scale_xyz(unit_of(vars->up), vu0_const_x(0xBF800000));
                    }
                    from = moby->position;
                    shape = func_00476F70(sweep.moby);
                    if (shape) {
                        from = vu0_add_xyz(from, vu0_scale_xyz(way, vu0_load_x(shape[5])));
                    }
                    way = vu0_add_xyz(from, vu0_scale_xyz(way, vu0_const_x(0xC0400000)));
                    if (sweep.moby != 0 && func_0054BD48(vars->hero->f26E4, 7) == 2) {
                        Motion *motion = func_00476ED0(sweep.moby);

                        if (motion == 0 && sweep.moby->parent != 0) {
                            motion = func_00476ED0(sweep.moby->parent);
                            if (motion == 0 || motion->f5C != sweep.moby) {
                                motion = 0;
                            }
                        }
                        if (motion != 0 && (motion->f0 & 0x8000)) {
                            motion = 0;
                        }
                        if (motion || sweep.moby->class->f46 == 0xD) {
                            if (motion == 0) {
                                vars->target = sweep.moby;
                                vars->part = 0;
                            } else if (motion->f5C == sweep.moby) {
                                vars->target = sweep.moby->parent;
                                vars->part = sweep.moby;
                            } else {
                                vars->target = sweep.moby;
                                vars->part = motion->f5C;
                            }
                            vars->f20 = vars->velocity;
                            vars->normal = vu0_scale_xyz(unit_of(way), vu0_const_x(0xBF800000));
                            func_00474368(moby, 2, -1);
                            break;
                        } else {
                            func_00474368(moby, 4, -1);
                        }
                    } else {
                        func_00474368(moby, 4, -1);
                    }
                    hook = func_0046DD08(0x260A, 0, 4);
                    if (hook) {
                        hook->f0(0);
                    }
                    trace(&from, &way, 6, sweep.moby, 0, vars->hero->f2F10);
                    if (hook) {
                        hook->f0(1);
                    }
                    moby->position = D_00239860[0];
                    vars->normal = unit_at(&D_00239860[2]);
                }
                func_004EB0F8(&moby->position, &ahead, 0);
                ahead = vu0_resize_at(&ahead, -1.0f);
                ahead = vu0_add_xyz(moby->position, ahead);
                func_00453CE8(&vars->life);
                if (vars->life < 0x85 && coll_test_line(&moby->position, &ahead, 0, moby, 0)) {
                    vars->normal = unit_at(&D_00239860[2]);
                    func_00474368(moby, 4, -1);
                }
                {
                    f32 a = func_00454328(moby->fF0, vars->f50);
                    f32 b = func_00454328(moby->fF4, vars->f54);

                    moby->fF0 = a;
                    moby->fF4 = b;
                }
            }
            break;
        }
    case 2:
        if (vars->target == 0 || vars->target->state == 0xFE || vars->target->state == 0xFD || func_00476ED0(vars->target) == 0
            || (func_00476ED0(vars->target)->f4 & 0x100)) {
            func_00474368(moby, 4, -1);
        } else {
            Entry entry = *func_L00_00705200(2);

            func_00421E38(moby, vars, (entry.f26 * 5 + 2) / 6, 1, 3, 4, 1);
        }
        vars->count++;
        {
            f32 a = func_00454328(moby->fF0, vars->f50 * 0.5f);
            f32 b = func_00454328(moby->fF4, vars->f54 * 0.5f);

            moby->fF0 = a;
            moby->fF4 = b;
        }
        break;
    case 3:
        if (vars->target == 0 || vars->target->state == 0xFE || vars->target->state == 0xFD || func_00476ED0(vars->target) == 0
            || (func_00476ED0(vars->target)->f4 & 0x100) || (vars->target->flags & 1)) {
            func_00474368(moby, 4, -1);
        } else {
            Entry entry = *func_L00_00705200(2);

            func_004222C8(moby, vars, (entry.f26 * 5 + 2) / 6, 4, 1);
            vars->count++;
            if (vars->count % 25 == 0) {
                func_00474E58(vars->target, moby, entry.f28 * 30.0f / entry.f26, 0x20800, moby->position, 0);
            }
        }
        break;
    case 4: {
        s32 single = 1;
        s32 burst;

        func_004E2EF0(0, 0, moby);
        if (func_0054BD48(vars->hero->f26E4, 7) == 4) {
            Entry entry = *func_L00_00705200(4);
            s32 level = func_005492C0(vars->hero->f26E4, 7);
            f32 range;

            if (level < 10) {
                range = entry.f2C * (level + 1);
            } else {
                range = entry.f2C * 10.0f + (level - 9) * entry.f2C * 0.11111100018f;
            }
            func_0042BE18(moby, 0.20000002f, range * vars->hero->f2FB0, entry.f28, 0, 0x800,
                          entry.f26 - (entry.f26 >> 2), entry.f26 + (entry.f26 >> 2), 7);
        }
        burst = 1;
        if (func_0054BD48(vars->hero->f26E4, 7) == 2) {
            single = vars->count < 6;
            func_004222C8(moby, vars, -1, 4, 0);
            func_00429F80(moby, vars->hero, vars, 7, single ^ 1);
        }
        if (func_0054BD48(vars->hero->f26E4, 7) == burst) {
            s32 level = func_005492C0(vars->hero->f26E4, 7);
            f32 time;

            if (level < 10) {
                time = (level + 1) * 3.0f;
            } else {
                time = (level - 9) * 0.333333f + 30.0f;
            }
            if (D_0021EE54 == 1) {
                time = 10.0f;
            }
            func_0041FC28(moby->position, vars->velocity, vars->normal, vars->hero, vars->fA8, time, 7);
            single = 0;
        }
        if (vars->fB0 == 0) {
            vu0_q way = unit_of(vars->normal);
            s32 hit = 1;

            if (vars->hit == 0) {
                vu0_q xy = vu0_pair_const_q(0, 0);

                way = vu0_join(xy, vu0_pair_const_q(0x3F800000, 0x3F800000));
                hit = 0;
            }
            func_L01_003E7AA8(&moby->position, &way, vars->fA4, vars->hero, &vars->up, single, hit, 1, 0);
        } else {
            vu0_q way = unit_of(vars->normal);
            s32 hit = 1;

            if (vars->hit == 0) {
                vu0_q xy = vu0_pair_const_q(0, 0);

                way = vu0_join(xy, vu0_pair_const_q(0x3F800000, 0x3F800000));
                hit = 0;
            }
            func_L01_003EA5A0(&moby->position, &way, vars->fA4, vars->hero, &vars->up, single, hit, 1, vars->fB0);
            func_L01_003E7AA8(&moby->position, &way, vars->fA4, vars->hero, &vars->up, 1, 1, 1, vars->fB0);
        }
        func_L01_0040FDF0(moby);
        return;
    }
    }
    shadow_blob_add(moby, 0.75f, 0.0f);
    if (moby->age < 0xFFFF) {
        moby->age++;
    }
    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD && is_outside(moby->position)) {
        func_L01_0040FDF0(moby);
    }
}
