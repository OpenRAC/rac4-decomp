/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
/* PAL near miss. BYTES 10/2196 (4 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_00475190 nonmatching/pal/shared/func_L01_00475190.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad00[0x3C];
    void (*f3C)(Hero *, s32, s32, s32, s32);
    u8 pad40[0xC];
    s32 (*f4C)(Hero *);
} Table;

typedef struct {
    vu0_q f0;
} View;

typedef struct {
    s32 kind;
    s32 flags;
    u8 pad08[0x8];
    s32 f10;
    f32 f14;
    u8 pad18[0xC];
    f32 f24;
} Shape;

/* What the healing gun keeps with its object. */
typedef struct {
    Hero *hero;
    Moby *carrier;
    Moby *target;
    s16 fC;
    u8 animated;
    u8 healing;
    f32 charge;
    s32 f14;
    s32 sound;
    Moby *shell;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x3];
    Shape *shape;
    u8 pad28[0x8];
    u8 f30;
    u8 pad31;
    s16 f32;
    u16 f34;
    u8 pad36[0x3A];
    f32 scale;
    u16 f74;
    u8 pad76[0x22];
    s32 f98;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[0x8];
    Moby *parent;
    s16 oClass;
    u8 entered;
    u8 padBF;
    vu0_q fC0[3];
};

struct Hero {
    u8 pad0000[0x14];
    Table *f14;
    u8 pad0018[0x384];
    s16 f39C;
    u8 pad039E[0x14AA];
    Moby *f1848;
    u8 pad184C[0x1B0];
    Moby *f19FC;
    u8 pad1A00[0x20];
    f32 f1A20;
    u8 pad1A24[0x5C];
    vu0_q f1A80;
    u8 pad1A90[0xB3C];
    s32 f25CC;
    u8 pad25D0[0x9D];
    u8 f266D;
    u8 pad266E[0x7B2];
    f32 f2E20;
    u8 pad2E24[0xCC];
    Moby *moby;
    u8 pad2EF4[0x8];
    View *f2EFC;
};

extern s32 D_0021E8A4;
Moby *D_00221A30 = 0;
extern void *D_00222B9C[];
extern Hero *D_003660F8[10];

extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern Moby *func_0046C1F0(s32, s32);
extern void func_0046C6B0(Moby *);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern void func_00474368(Moby *, s32, s32);
extern f32 func_00476080(f32 *, f32, f32);
extern Shape *func_00476ED0(Moby *);
extern u8 *func_00476F40(Moby *);
extern Shape *func_00476F70(Moby *);
extern void func_004E2938(s32, Moby *);
extern s32 func_004E3078(s32, s32, Moby *, vu0_q *, s32);
extern Hero *func_00511EB8(Moby *);
extern void func_00511F00(Moby *, Vars *);
extern void func_005176C8(Hero *, s32);
extern void func_005179B0(Hero *);
extern s32 func_00523BD8(Hero *, s32, s32, vu0_q *);
extern s32 func_L00_006263E8(s32);
extern s32 func_L00_006CF328(Hero *, s32);
extern void func_L01_00475A28(Moby *);
extern s32 func_L01_00475A50(Moby *, Moby *);
extern vu0_q func_L01_00475B80(Moby *);
extern void func_L01_00475D18(Moby *);
extern void func_L01_00475ED0(Moby *, Moby *);
extern void func_L01_004761B8(Moby *, Moby *, vu0_q *, vu0_q *);
extern void func_L01_0053C428(s32, Moby *, u32, f32, const vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

typedef struct {
    vu0_q dir;
} Way;

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(a, b);
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(d, d), vu0_ones(), acc), saved));
}

/* The square of the distance of two points on the ground. */
static __inline__ f32 flat_square(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b)));
    return vu0_read_x(sum[0]);
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* Where a value lies between two others, from 0 to 1. */
static __inline__ f32 share_of(f32 from, f32 to, f32 value) {
    f32 share = (value - from) / (to - from);

    share = share < 1.0f ? share : 1.0f;
    return share > 0.0f ? share : 0.0f;
}

static __inline__ s32 number_of(Hero *hero) {
    return hero->f14->f4C(hero);
}

/* Shows the gun's beam in a colour, on the machine whose player holds it. */
static __inline__ void show_beam(Hero *hero, Moby *moby, u32 color, f32 size, vu0_q *end, s32 kind) {
    if (hero->f266D != 0) {
        func_L01_0053C428(number_of(hero), moby, color, size, end, kind, -1, 4, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
}

/* Whether the hero is about to fire. */
#define IS_FIRING(hero) ((hero)->f2E20 > 0.0f && (hero)->f25CC != 0x17 && (hero)->f25CC != 0x18 && (hero)->f25CC != 0x19 && (hero)->f25CC != 0x1A)

/* Has the ball round the healed object drawn. */
static __inline__ void show_ball(Moby *moby) {
    void (*draw)(Moby *) = func_L01_00475D18;

    func_00449A28(D_00222B9C, draw, moby);
}

/* Runs the healing gun: it looks for a friend in front of the hero, heals the one it holds and shows the ball round it. */
void func_L01_00475190(Moby *moby) {
    Vars *vars = moby->vars;
    Hero *hero;
    Way spot;
    Way end;
    Way way;

    if (vars->hero && vars->hero->f25CC == 1) {
        vars->hero->f14->f3C(vars->hero, 0x1D, 1, 0, 1);
    }
    switch (moby->state) {
    case 0:
        moby->f30 = 0xFF;
        func_00511F00(moby, vars);
        moby->entered &= ~4;
        moby->f34 |= 8;
        vars->fC = -1;
        vars->charge = 0.0f;
        vars->f14 = -1;
        vars->sound = -1;
        if (vars->hero) {
            moby->f74 |= 2;
        } else if (vars->carrier) {
            moby->f74 |= 1;
        }
        func_00474368(moby, 1, -1);
        break;
    case 1:
        hero = vars->hero;
        if (hero) {
            Moby *target;
            f32 limit;
            f32 share;

            if (IS_FIRING(hero) && hero->f266D != 0 && func_L00_006263E8(number_of(hero)) == 0) {
                show_beam(hero, moby, 0x800FF000, 0.7f, 0, 0x56);
            }
            func_0046D258(moby, 0, &spot.dir);
            limit = 8.0f;
            if (D_0021E8A4 != 1) {
                limit = 14.0f;
            }
            way.dir = vu0_resize_copy(vu0_sub_xyz(hero->f1A80, spot.dir), limit);
            share = share_of(0.45f, 1.0f, hero->f1A20);
            target = 0;
            if (share != 0.0f && hero->f19FC && func_L01_00475A50(moby, hero->f19FC)) {
                if (flat_square(hero->f19FC->position, spot.dir) < 196.0f) {
                    Shape *shape;
                    f32 far;

                    target = hero->f19FC;
                    far = ratio(distance(vars->hero->f2EFC->f0, target->position), 150.0f);
                    end.dir = target->position;
                    shape = func_00476F70(target);
                    if (shape) {
                        end.dir = vu0_add_xyz(end.dir, vu0_scale_xyz(target->fC0[2], vu0_load_x(shape->f14)));
                    }
                    if (hero->f266D != 0 && IS_FIRING(hero) && func_L00_006263E8(number_of(hero)) == 0) {
                        f32 size = fabs_asm(0.9f - far * 0.65f);

                        show_beam(hero, moby, 0xFF00FFFF, size, &end.dir, 0x26);
                    }
                    vars->hero->f1848 = target;
                }
            }
            func_L01_004761B8(moby, target, &spot.dir, &way.dir);
            {
            vu0_q joint[5];
            s32 action = func_00523BD8(hero, 0, 1, joint);
            if (func_L01_00475A50(moby, vars->target) && (func_L00_006CF328(hero, 0) || action == 8 || action == 4)) {
                if (!vars->animated) {
                    func_005176C8(hero, -1);
                    vars->animated = 1;
                }
                func_L01_00475ED0(moby, vars->target);
            } else {
                if (vars->animated) {
                    func_005179B0(hero);
                    vars->animated = 0;
                }
                func_L01_00475A28(moby);
            }
            }
        } else if ((moby->entered & 4) && vars->target) {
            if (func_L01_00475A50(moby, vars->target)) {
                func_L01_00475ED0(moby, vars->target);
            }
        } else {
            func_L01_00475A28(moby);
        }
        break;
    }
    if (vars->healing) {
        vu0_q ball;

        func_00476080(&vars->charge, 1.0f, 0.41666666f);
        show_ball(moby);
        ball = func_L01_00475B80(vars->target);
        if (!vars->shell || vars->shell->state == 0xFE || vars->shell->state == 0xFD) {
            vars->shell = func_0046C1F0(0x2748, 0);
            vars->shell->parent = moby;
            vars->shell->f30 = 0xFF;
            vars->shell->f32 = 0xFF;
            D_00221A30 = vars->shell;
        }
        if (vars->shell) {
            vars->shell->scale = vars->shell->shape->f24 * vec_w(ball);
            vars->shell->position = ball;
            vars->shell->state = 8;
            if (vars->target && vars->target->oClass == 0x268B) {
                if (func_00476ED0(vars->target)->flags & 4) {
                    vars->shell->f98 = vars->shell->shape->f10;
                } else {
                    vars->shell->f98 = 0;
                }
            }
        }
    } else if (vars->charge > 0.0f) {
        if (!vars->target) {
            vars->charge = 0.0f;
        } else if (vars->target->f34 & 1) {
            vars->charge = 0.0f;
        } else {
            func_00476080(&vars->charge, 0.0f, 0.35833335f);
            if (vars->charge > 0.0f) {
                show_ball(moby);
            }
        }
    }
    if (!vars->healing && vars->shell) {
        func_0046C6B0(vars->shell);
        vars->shell = 0;
        D_00221A30 = 0;
    }
    if (vars->charge != 0.0f && vars->target) {
        if (vars->target->oClass == 0x268B) {
            u8 *mind = func_00476F40(vars->target);

            if (mind) {
                mind[0x13] = 2;
            }
        } else {
            Hero *friend = func_00511EB8(vars->target);
            s32 i;

            if (!friend) {
                for (i = 0; friend = D_003660F8[i], i < 10; i++) {
                    if (friend && friend->moby == vars->target) {
                        break;
                    }
                }
            }

            if (friend) {
                friend->f39C = 2;
            }
        }
        if (vars->sound == -1) {
            vars->sound = func_004E3078(1, 4, moby, &vars->target->position, 0x260A);
        }
    } else {
        func_004E2938(1, moby);
    }
}
