/* cflags: @divpad -mvu0-use-vf0-vf2 */
/* PAL near miss. MATCH, only with the code marked FAKEMATCH.
 * Check: python3 tools/check_func.py --version pal func_00517D00 nonmatching/pal/game/func_00517D00.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct Hero Hero;
typedef struct Moby Moby;
typedef struct Target Target;

typedef struct {
    u8 pad0[0x1C];
    s32 (*sameTeam)(Hero *, s32);
    u8 pad20[0x3C - 0x20];
    s32 (*setState)(Hero *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*pad)(Hero *);
} HeroOps;

/* What a moby of a class keeps; each of the three is read here for its own class. */
typedef union {
    void *child;
    struct {
        u8 pad0[0x12];
        u8 b12;
    } item;
    struct {
        u8 pad0[0x2E4];
        u8 team;
    } node;
} MobyVars;

typedef struct {
    u8 pad0[0xC];
    u8 anims;
} MobyClass;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[3];
    MobyClass *class_;
    Moby *next;
    u8 pad2C[0xAC - 0x2C];
    MobyVars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 classId;
};

/* One of the things that the hero holds. */
typedef struct {
    Moby *moby;
    Moby *second;
    u8 pad8[0x19 - 8];
    u8 delay;
    u8 b1A;
    u8 pad1B;
    u8 mode;
    u8 b1D;
    u8 pad1E[2];
    s32 f20;
    s32 f24;
    s32 item;
    u8 pad2C[4];
    vu0_q f30[2];
} Hand;

typedef struct {
    u8 pad0[0x1A4];
    s32 held;
    u8 pad1A8[0x1C0 - 0x1A8];
    s32 pressed;
} Buttons;

struct Hero {
    u8 pad0[0x14];
    HeroOps *ops;
    u8 pad18[0xA0 - 0x18];
    vu0_q pos;
    u8 padB0[0x370 - 0xB0];
    s32 f370;
    u8 pad374[0x3B8 - 0x374];
    s16 h3B8;
    u8 pad3BA[0x5F0 - 0x3BA];
    Target *target;
    s16 h5F4;
    u8 pad5F6[0x1870 - 0x5F6];
    s32 f1870;
    u8 pad1874[0x1A50 - 0x1874];
    u16 flags1A50;
    u8 pad1A52[0x1A90 - 0x1A52];
    f32 f1A90;
    u8 pad1A94[0x22F0 - 0x1A94];
    Hand hand[4];
    u8 pad2430[0x24B0 - 0x2430];
    s32 last[6];
    u8 pad24C8[0x25CC - 0x24C8];
    s32 state;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 type;
    u8 pad25D8[0x265A - 0x25D8];
    u8 b265A;
    u8 pad265B[0x2664 - 0x265B];
    u8 b2664;
    u8 pad2665;
    u8 b2666;
    u8 pad2667[0x266B - 0x2667];
    u8 b266B;
    u8 b266C;
    u8 local;
    u8 pad266E[0x2674 - 0x266E];
    s32 wanted[6];
    s32 next[6];
    s32 pending[6];
    s32 request[6];
    s32 loading;
    s32 f26D8;
    u8 pad26DC[0x26E4 - 0x26DC];
    void *inventory;
    u8 pad26E8[0x2CE8 - 0x26E8];
    f32 f2CE8;
    u8 pad2CEC[4];
    vu0_q f2CF0;
    u8 pad2D00[0x2E20 - 0x2D00];
    f32 health;
    u8 pad2E24[0x2ED3 - 0x2E24];
    u8 b2ED3;
    u8 pad2ED4[0x2EE0 - 0x2ED4];
    s32 f2EE0;
    u8 pad2EE4[4];
    s32 f2EE8;
    u8 pad2EEC[8];
    s32 f2EF4;
    u8 pad2EF8[8];
    Buttons *buttons;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 index;
    u8 pad2F14[0x2FC4 - 0x2F14];
    u8 b2FC4;
};

typedef struct {
    u8 pad0[0x20];
    s16 classId;
    u8 pad22[0x40 - 0x22];
    s16 h40;
} Item;

typedef struct {
    u8 pad0[0xA8];
    u8 remap[0x100];
} Options;

typedef struct {
    u8 pad0[0x27];
    u8 item[2];
} Stats;

extern s32 D_0021DE98;
extern s32 D_0021EE54;
extern s32 D_0021F218;
extern u8 D_00220C4C;
extern s32 D_00241C00[];
extern Options D_00171DB8;
extern Stats D_00171BC0;
extern Moby *D_L01_00222E34;

extern void func_0043A0F8(s32, s32);
extern s32 func_0043A320(s32);
extern s32 func_00453D80(u8 *);
extern void func_0046C6B0(void *);
extern s32 func_00472E70(s32, s32);
extern void func_00474148(Moby *, s32, s32, f32);
extern s32 func_00490330(s32, s32, s32 *, Buttons *);
extern s32 func_004913B8(s32, s32);
extern void func_00497828(s32, s32);
extern void func_00497998(s32, s32, s32);
extern void func_004979B8(s32, s32);
extern void func_004979D8(s32);
extern void func_00497B40(void);
extern s32 func_004A8978(s32);
extern s32 func_004A8B20(s32);
extern void func_004E29B8(Moby *, s32);
extern Hero *func_00511CD8(void);
extern void func_00515B28(Hero *);
extern Target *func_00516EF8(Hero *, f32, f32, f32, f32, vu0_q *, s32, s32);
extern void func_005179B0(Hero *);
extern Item *func_0054A290__pal(s32, s32);
extern s32 func_0054A308(void *, s32);

/* The distance between two points on the ground plane. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(way, way)), saved));
}

/* Remembers the item in hand, to take it out again later. */
static __inline__ void stow(Hero *hero) {
    if (hero->hand[0].item != 0 && hero->hand[0].item != 0xD) {
        hero->pending[0] = hero->hand[0].item;
    }
}

/* Takes out item 0xD. */
static __inline__ void draw(Hero *hero, s32 slot, s32 *changed) {
    hero->next[slot] = 0xD;
    if (hero->local) {
        func_00497998(hero->ops->pad(hero), 0xD, 0);
    }
    *changed = 1;
    if (hero->state == 0x91) {
        hero->ops->setState(hero, 0, 1, 0, 1);
    }
}

/* Takes the remembered item out again after item 0xE. */
static __inline__ void restore(Hero *hero, s32 slot, s32 *changed) {
    if (slot == 0 && hero->b266C == 0 && hero->hand[0].item == 0xE && hero->pending[0] != 0 && hero->next[0] == 0) {
        *changed = 1;
        hero->next[0] = hero->pending[0];
        if (hero->next[0] == 0xE) {
            hero->next[0] = 1;
        }
    }
}

static __inline__ void reset(Moby *moby) {
    if (moby != NULL && moby->class_->anims >= 3) {
        func_00474148(moby, 2, 2, 0.0f);
    }
}

/* Decides which item the hero holds next, and starts the change. */
void func_00517D00(Hero *hero, s32 slot) {
    s32 when;
    vu0_q at;
    s32 old = hero->last[slot];
    s32 changed;
    s32 check;
    s32 got;

    if ((D_0021DE98 == 1 || D_0021DE98 == 0x15) && D_0021F218 < 8 && D_00241C00[0] == 0 && slot == 0
        && hero->hand[0].item == 1) {
        return;
    }
    if (slot == 0 && hero->b2666 != 0 && hero->hand[0].item != 1) {
        hero->b266B = 1;
        hero->b266C = 0;
    }
    if (hero->local && slot == 0 && hero->hand[0].item == 1 && hero->pending[0] == 0
        && func_004A8B20(hero->ops->pad(hero)) != 0) {
        hero->last[0] = func_004A8B20(hero->ops->pad(hero));
    }
    if (hero->b2664 != 0 && slot == 0 && (hero->b266B == 0 || hero->hand[0].item == 1)) {
        hero->b266B = 0;
        return;
    }
    changed = 0;
    check = 1;
    if (D_0021EE54 == 1 && func_0054A308(hero->inventory, 0xD) != 0) {
        if (D_00220C4C != 0) {
            if (func_00490330(0x80, 3, NULL, hero->buttons) != 0 && slot == 0 && hero->hand[0].item != 0xD) {
                s32 near = 0;
                Moby *moby;

                for (moby = D_L01_00222E34; moby != NULL; moby = moby->next) {
                    if (moby->classId == 0x2075) {
                        MobyVars *vars = moby->vars;

                        if (vars->node.team == 10 || hero->ops->sameTeam(hero, vars->node.team) == 0) {
                            if (distance_xy(moby->pos, (hero != 0 ? hero : func_00511CD8())->pos) <= 8.0f) {
                                near = 1;
                            }
                        }
                    }
                }
                if (near) {
                    draw(hero, slot, &changed);
                    check = 0;
                }
            }
        } else {
            s32 mask = D_00171DB8.remap[hero->index] == 0 ? 2 : 0x20;

            if (hero->f2EE0 != 0 && hero->h3B8 < 8) {
                hero->h3B8 = 8;
            }
            if (0.0f < hero->health
                && (func_00490330(mask, 8, &when, hero->buttons) != 0
                    || (func_00490330(0x10, 8, &when, hero->buttons) != 0 && hero->hand[0].item == 0xD))) {
                if (slot == 0 && hero->state != 0x14 && hero->h3B8 == 0
                    && !(hero->hand[0].item == 5 && (hero->state == 1 || hero->state == 0x1D))
                    && !(hero->local && func_004A8978(hero->ops->pad(hero)) != 0)) {
                    if (hero->hand[0].item == 0xD) {
                        if (hero->local) {
                            func_004979D8(hero->ops->pad(hero));
                        }
                        hero->h3B8 += 8;
                        changed = 1;
                    } else {
                        stow(hero);
                        draw(hero, slot, &changed);
                        hero->h3B8 += 8;
                    }
                }
            }
            if (hero->hand[0].item == 0xD) {
                if (hero->hand[0].moby->vars->item.b12 != 0) {
                    at = hero->f2CF0;
                    hero->target = func_00516EF8(hero, 8.0f, hero->f2CE8, 90.0f, 90.0f, &at, 0x11, 1);
                    hero->h5F4 = 1;
                }
            } else if ((hero->buttons->pressed & func_004913B8(1, hero->index)) == 0) {
                hero->target = NULL;
                hero->h5F4 = 0;
            }
        }
    }
    if (check && (func_00490330(0x80, 3, NULL, hero->buttons) != 0 || hero->b266B != 0) && slot == 0
        && hero->hand[0].item != 1 && hero->b266C == 0 && hero->b2ED3 == 0) {
        if (hero->b266B != 0) {
            stow(hero);
        }
        hero->next[slot] = 1;
        changed = 1;
        if (hero->local && D_0021EE54 != 1) {
            func_004979D8(hero->ops->pad(hero));
        }
        func_00497B40();
    }
    if (D_0021EE54 != 1) {
        if (slot == 0 && hero->type == 0xF) {
            func_00497828(hero->ops->pad(hero), 1);
            if (hero->hand[0].item != 2) {
                hero->next[0] = 2;
                hero->pending[0] = hero->hand[0].item;
                changed = 1;
                func_00497998(hero->ops->pad(hero), 2, 0);
            }
            hero->b2FC4 = 1;
        }
        if (slot == 0 && hero->type != 0xF && hero->hand[0].item == 2 && hero->f2EF4 == 0 && hero->pending[0] != 0
            && hero->b266C == 0) {
            hero->next[0] = hero->pending[0];
            changed = 1;
            hero->pending[0] = 0;
        }
    }
    restore(hero, slot, &changed);
    hero->b2ED3 = 0;
    restore(hero, slot, &changed);
    if (slot == 0) {
        if (hero->b266C != 0 && hero->hand[0].item != 0xE && hero->next[0] != 0xE && hero->type != 0x14) {
            stow(hero);
            changed = 1;
            hero->next[0] = 0xE;
        }
        if (hero->b266C == 0 && hero->b2FC4 == 0 && hero->hand[0].item != 0xD
            && (((hero->buttons->held & 0x20) && hero->next[0] != 0xD) || (hero->buttons->held & 8)) && hero->b2666 == 0
            && (hero->state != 0x13 || hero->f370 >= 8) && hero->state != 0x14 && hero->hand[0].item != hero->last[slot]
            && hero->last[slot] != 0 && hero->f2EE0 == 0) {
            hero->next[slot] = hero->last[slot];
            changed = 1;
            func_00497B40();
        }
    }
    if (hero->request[slot] != 0) {
        hero->request[slot] = 0;
        if (hero->pending[slot] != 0 && hero->pending[slot] != hero->hand[slot].item
            && (hero->pending[slot] == 0x14 || hero->pending[slot] == 1
                || func_0054A308(hero->inventory, hero->pending[slot]) != 0)) {
            s32 item = hero->pending[slot];

            if (item == 0x14) {
                item = 0;
            }
            if (hero->pending[slot] != 1) {
                hero->last[slot] = item;
            }
            hero->next[slot] = item;
            hero->pending[slot] = 0;
            if (hero->local) {
                func_00497998(hero->ops->pad(hero), item, 0);
            }
            if (slot == 0) {
                func_0054A290__pal(hero->next[0], 0)->h40 = 0x20;
            }
            changed = 1;
        }
    }
    got = 0;
    if (hero->wanted[slot] != 0 && hero->f2EE0 == 0) {
        if (hero->wanted[slot] != hero->next[slot]) {
            s32 want;

            /* FAKEMATCH: the same sets in both arms, repeated below. The disc loads a 1 for a compare whose branch is gone
             * (+0x9B8) and then reads wanted[slot] again through a fresh address, so a test with two arms stood here. What
             * it compared and what told the arms apart has left no trace; the item 1 is a guess. */
            if (hero->wanted[slot] == 1) {
                changed = 1;
                got = 1;
            } else {
                changed = 1;
                got = 1;
            }
            want = hero->wanted[slot];
            if (want == 0x14) {
                hero->next[slot] = 0;
                hero->last[slot] = 0;
            } else if (!(D_0021EE54 == 1 && hero->state == 0x15)) {
                hero->next[slot] = want;
                if (want != 1) {
                    hero->last[slot] = want;
                }
                if (slot == 0) {
                    func_0054A290__pal(hero->next[0], 0)->h40 = 0x20;
                }
            }
            changed = 1;
            got = 1;
        } else {
            hero->wanted[slot] = 0;
        }
    }
    if (slot == 0 && hero->f2EE8 != 0
        && (changed || (hero->wanted[0] != 0 && hero->wanted[0] != hero->next[0]))) {
        if (hero->next[0] != 0xE && hero->next[0] != 1) {
            hero->next[0] = 0;
            changed = 0;
            hero->loading = 0;
            hero->wanted[0] = 0;
        }
    }
    if (hero->hand[slot].mode == 2) {
        changed = 0;
    }
    if (hero->hand[slot].mode == 1 && hero->hand[slot].delay == 0) {
        hero->hand[slot].delay = hero->hand[slot].b1D;
    }
    if (func_00453D80(&hero->hand[slot].delay) == 0) {
        /* FAKEMATCH: the same test in both arms. The disc still loads b266C (+0xAEC) for a branch that is gone; what told
         * the arms apart has left no trace. */
        if (hero->b266C != 0) {
            if (hero->next[slot] != 0xD) {
                changed = 0;
            }
        } else if (hero->next[slot] != 0xD) {
            changed = 0;
        }
    }
    if (slot == 0) {
        if (changed) {
            Moby *moby = hero->hand[0].moby;

            if (moby != NULL && moby->state != 0xFE && moby->state != 0xFD) {
                func_004E29B8(moby, 1);
            }
            changed = 0;
            hero->loading = hero->next[slot];
        }
        if (hero->loading != 0) {
            s32 id = func_0054A290__pal(hero->loading, 0)->classId;

            if (func_0043A320(id) == 0) {
                func_0043A0F8(id, hero->index);
            } else {
                hero->next[slot] = hero->loading;
                changed = 1;
                hero->loading = 0;
            }
        }
    }
    if (changed) {
        hero->hand[slot].f20 = 3;
        func_00515B28(hero);
        hero->f1870 = func_00472E70(0x2A, 0x4B);
        if (hero->b265A != 0) {
            func_005179B0(hero);
        }
        if (slot == 0) {
            if (hero->local) {
                if (hero->next[0] == 0xD && func_004A8B20(hero->ops->pad(hero)) != 0xD) {
                    hero->f26D8 = func_004A8B20(hero->ops->pad(hero));
                    func_004979B8(hero->ops->pad(hero), hero->next[0]);
                } else if (hero->hand[slot].item == 0xD && func_004A8B20(hero->ops->pad(hero)) == 0xD) {
                    func_004979B8(hero->ops->pad(hero), hero->f26D8);
                }
            }
            if (hero->hand[slot].item == 6 && hero->hand[slot].moby != NULL && hero->hand[slot].moby->classId == 0x2094) {
                MobyVars *vars = hero->hand[slot].moby->vars;

                if (vars != NULL && vars->child != NULL) {
                    func_0046C6B0(vars->child);
                    vars->child = NULL;
                }
            }
            switch (hero->next[slot]) {
            case 5:
                hero->f1A90 = 207.0f;
                break;
            case 4:
                hero->f1A90 = 120.0f;
                break;
            case 2:
                hero->f1A90 = 35.0f;
                break;
            case 3:
                hero->f1A90 = 30.0f;
                break;
            case 1:
            case 14:
                hero->f1A90 = 0.0f;
                break;
            default:
                hero->f1A90 = 20.0f;
                break;
            }
            hero->flags1A50 &= ~0x20;
        }
        hero->hand[slot].b1A = 0;
        hero->wanted[slot] = 0;
        hero->b266B = 0;
        hero->b266C = 0;
        reset(hero->hand[slot].moby);
        if (hero->hand[slot].second != NULL && slot != 3 && hero->hand[slot].second->class_->anims >= 3) {
            func_00474148(hero->hand[slot].second, 2, 2, 0.0f);
        }
        hero->hand[slot].f24 = 3;
    } else if (got) {
        hero->next[slot] = 0;
    }
    if (D_0021EE54 != 1 && slot == 0 && old != hero->last[0] && hero->last[0] != 0) {
        D_00171BC0.item[hero->index] = hero->last[0];
    }
}
