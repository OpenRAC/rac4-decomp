/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x3C];
    s32 (*f3C)(Hero *, s32, s32, s32, s32);
    void (*f40)(Hero *, vu0_q *, s32, s32, s32);
    u8 pad44[8];
    s32 (*f4C)(Hero *);
} HeroOps;

typedef struct {
    u8 pad0[0x49];
    u8 f49;
} MobyVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x2C - 0x20];
    u8 hit;
    u8 pad2D;
    s16 f2E;
    u8 pad30[4];
    u16 flags;
    u8 pad36[0x68 - 0x36];
    s8 team;
    u8 pad69[0xAC - 0x69];
    MobyVars *vars;
    u8 padB0[8];
    Moby *parent;
    s16 classId;
};

typedef struct {
    u8 pad0[0x10];
    Vec pos;
    Moby *source;
    s32 flags;
    u8 type;
    u8 f29;
    u8 pad2A[2];
    f32 damage;
    s32 flags2;
    u8 pad34[8];
    Moby *target;
} Hit;

typedef struct {
    u8 pad0[0x26];
    s16 f26;
    u8 pad28[0x38 - 0x28];
} WeaponData;

typedef struct {
    s32 f0;
    u8 pad4[0x2DC - 4];
    s16 f2DC;
} Vehicle;

typedef struct {
    u8 pad0[0x2F10];
    s32 index;
} OtherHero;

typedef struct {
    s32 mask;
    u8 pad4[0x266D - 4];
    u8 local;
} Owner;

typedef struct {
    u8 pad0[0x3C];
    s32 f3C;
} Camera;

typedef struct {
    u8 pad0[0x1E];
    u8 f1E;
    u8 f1F;
} Xp;

typedef struct {
    u8 pad0[0x2C4];
    u16 count[8][9];
} Counts;

typedef struct {
    u8 pad0[4];
    s32 damage;
    u8 pad8[0x2A0 - 8];
} PlayerStat;

struct Hero {
    u8 pad0[0x14];
    HeroOps *ops;
    u8 pad18[8];
    vu0_q m[4];
    u8 pad60[0xA0 - 0x60];
    vu0_q pos;
    u8 padB0[0x130 - 0xB0];
    Vec vel;
    u8 pad140[0x150 - 0x140];
    Vec vel2;
    u8 pad160[0x39C - 0x160];
    s16 h39C;
    u8 pad39E[0x3BA - 0x39E];
    s16 h3BA;
    u8 pad3BC[0x3DA - 0x3BC];
    s16 h3DA;
    u8 pad3DC[0x410 - 0x3DC];
    s16 h410;
    u8 pad412[2];
    s16 h414;
    s16 h416;
    u8 pad418[2];
    s16 h41A;
    u8 pad41C[4];
    s16 h420;
    s16 h422;
    u8 pad424[0x437 - 0x424];
    u8 b437;
    u8 pad438[0x4FE - 0x438];
    s16 h4FE;
    u8 pad500[0x534 - 0x500];
    Hit *f534;
    u8 pad538[0x25C4 - 0x538];
    f32 scale;
    u8 pad25C8[4];
    s32 state;
    u8 pad25D0[4];
    s32 type;
    u8 pad25D8[0x266D - 0x25D8];
    u8 local;
    u8 pad266E[0x2DF4 - 0x266E];
    Moby *f2DF4;
    OtherHero *f2DF8;
    Moby *f2DFC;
    s32 f2E00;
    u8 b2E04;
    u8 b2E05;
    u8 pad2E06[0x2E20 - 0x2E06];
    f32 health;
    u8 pad2E24[0x2E78 - 0x2E24];
    s32 f2E78;
    s32 f2E7C;
    f32 f2E80;
    u8 pad2E84[0x2EBC - 0x2E84];
    s32 f2EBC;
    u8 pad2EC0[0x2ED5 - 0x2EC0];
    s8 b2ED5;
    u8 pad2ED6[0x2EF0 - 0x2ED6];
    Moby *moby;
    Vehicle *f2EF4;
    u8 pad2EF8[4];
    vu0_q *f2EFC;
    void *pad2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 index;
    u8 pad2F14[4];
    s32 f2F18;
    u8 pad2F1C[0x2FB4 - 0x2F1C];
    s32 f2FB4;
};

extern s32 D_0021DE3C;
extern s32 D_0021EE54;
extern s32 D_0021EE58;
typedef struct {
    f32 rate;
} Rate;

extern Rate D_0021DE7C;
s32 D_00220C58 = 1;
extern s32 D_00220C20;
extern u32 D_00220C28;
extern Hit D_002424C0[];
extern Xp D_00171BC0;
extern PlayerStat D_0020B500[];
extern Counts D_00354630;

extern void func_00519030(Hero *);
extern void func_00519010(Hero *);
extern Moby *func_00476F70(Moby *);
extern s32 func_0045D348(void);
extern void func_00497B68(s32, s32);
extern s32 func_00518C90(Hero *, Moby *, s32);
extern Owner *func_00512138(s32);
extern s32 func_00547E88(u32);
extern WeaponData *func_0054B068(s32);
extern s32 func_001633D8(void);
extern void *func_0053DDA0(Hero *, s32, s32);
extern void *func_0053DCD0(Hero *, s32, s32, s32);
extern void func_0053DE58(void *, void *, s32);
extern void func_00513880(Hero *, f32);
extern void func_00514048(Hero *);
extern Hit *func_004756A8__pal(Moby *, s32, s32);
extern void func_00439288(s32, void *);
extern void func_00520E68(Hero *, s32, s32);
extern void func_0043DF68(s32, vu0_q, s32, f32, f32, f32);
extern void func_00518C08(Hero *, vu0_q *, f32, f32, s32);
extern void func_00525FB8(Hero *, vu0_q *, vu0_q *, f32);
extern vu0_q func_004FF0F0(vu0_q, f32);
extern void func_00477F78(Moby *, s32 *);

static __inline__ f32 scaled(f32 rate, f32 value, f32 step) {
    return rate * value * step;
}

static __inline__ Hit *hit_of(Moby *moby) {
    Hit *hit = 0;
    if (moby->hit != 0xFF)
        hit = &D_002424C0[moby->hit];
    return hit;
}

static __inline__ Hit *queued_hit(Moby *moby, s32 mask, s32 preserve) {
    if (moby->hit == 0xFF || D_002424C0[moby->hit].target != moby)
        return 0;
    return func_004756A8__pal(moby, mask, preserve);
}

static __inline__ s32 lacks(s32 flags, s32 mask) {
    return (flags & mask) == 0;
}

static __inline__ void put_byte(void *event, u8 value) {
    u8 b = value;
    func_0053DE58(event, &b, 1);
}

/* The direction (-1, 0, 0) of the hero in world space. */
static __inline__ void push_back(Hero *hero, vu0_q *out) {
    vu0_q p[1];

    vu0_q xy = vu0_pair_const_q(0xBF800000, 0);
    vu0_q zw = vu0_pair_const_q(0, 0);

    *out = pcpyld_asm(zw, xy);
    p[0] = vu0_turn4(*out, hero->m);
    *out = p[0];
}

/* The last moby up the chain of parents, eight steps at most. */
static __inline__ Moby *root_of(Moby *m) {
    Moby *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

    return (p1 = m->parent) == 0 ? m
         : (p2 = p1->parent) == 0 ? p1
         : (p3 = p2->parent) == 0 ? p2
         : (p4 = p3->parent) == 0 ? p3
         : (p5 = p4->parent) == 0 ? p4
         : (p6 = p5->parent) == 0 ? p5
         : (p7 = p6->parent) == 0 ? p6
         : (p8 = p7->parent) == 0 ? p7 : p8;
}

static __inline__ s32 carried_by_vehicle(Moby *a) {
    return a != 0 && a->classId == 0x1097 && a->vars != 0 && a->vars->f49 != 0;
}

static __inline__ void send_death(Hero *hero, s32 kind) {
    void *msg = func_0053DCD0(hero, kind, 0, 0);

    if (hero->f2DF8 != 0)
        put_byte(msg, hero->f2DF8->index);
    else
        put_byte(msg, 0xFF);
    if (hero->b2E05 != 0)
        put_byte(msg, 0x2D);
    else
        put_byte(msg, 0xF);
    hero->f2DF8 = 0;
}

/* Handles the hit pending on the hero's moby; returns 1 when the hit counts. */
s32 func_005196E0(Hero *hero, s32 apply) {
    Hit *hit;
    Moby *source;
    Moby *top;
    Moby *record;
    Moby *topRecord;
    s32 hit8;
    s32 extra;
    s32 partial;
    f32 amount;
    s32 special;
    s32 stop;
    s32 team;
    s32 big;
    vu0_q push;

    if (hero->h420 != 0)
        return 0;
    if (hero->type == 0x14)
        return 0;
    if (hero->state == 0x7A)
        return 0;
    if (hero->state == 0x71)
        return 0;
    if (D_0021DE3C != 0)
        return 0;
    if (hero->h422 != 0)
        return 0;
    func_00519030(hero);
    if (hero->state == 0x31)
        return 0;
    if (hero->h39C == 0 && 0.0f < hero->health && hero->state != 6 && hero->state != 0x16
        && hero->state != 0x98 && hero->state != 0x8E)
        func_00519010(hero);
    team = -1;
    if (hero->moby->hit == 0xFF)
        return 0;
    hit = hit_of(hero->moby);
    source = hit->source;
    if (source == 0)
        return 0;
    if (hit->target != hero->moby)
        return 0;
    if (!(hit->flags & 9))
        return 0;
    hit8 = (hit->flags >> 3) & 1;
    extra = 0;
    amount = 0.0f;

    if (!hit8) {
        if (!(source->classId == 0x1099 || source->classId == 0x1095
              || (source->classId == 0x23FA && hero->f2E7C == 1))) {
            if ((hero->type == 7 || hero->h39C != 0) && !(hit->flags2 & 0x200)) {
                if (!(hit->damage > hero->f2E80))
                    return 0;
                amount = hit->damage;
                extra = 1;
                hit->damage = amount - hero->f2E80;
            }
        }
    }
    if (D_0021EE54 == 0 && D_0021EE58 == 0) {
        if (!hit8) {
            if (!(source != 0 && (source->classId == 0x1099 || (source->classId == 0x23FA && hero->f2E7C == 1)))) {
                if (hero->type == 7 || hero->h39C != 0) {
                    if (!(hit->damage > hero->f2E80))
                        return 0;
                    amount = hit->damage;
                    extra = 1;
                    hit->damage = amount - hero->f2E80;
                }
            }
        }
    }
    if (!hit8 && source != 0 && source->classId == 0x23FA && hero->f2E7C == 1) {
        if (hero->h39C >= 0x21)
            return 0;
        if (hit != 0 && hit->f29 == 3 && hero->f2E80 == hit->damage)
            return 0;
    }
    if (D_0021EE54 == 0 && D_0021EE58 == 1) {
        top = source;
        while (top->parent != 0)
            top = top->parent;
        topRecord = func_00476F70(top);
        if (topRecord != 0) {
            Moby *own = func_00476F70(hero->moby);
            if (top->classId == 0x23F7 && topRecord->f2E == own->f2E)
                return 0;
        }
    }
    if (hit->damage != 0.0f && func_0045D348()) {
        D_00171BC0.f1E = 0;
        D_00171BC0.f1F = 0;
        func_00497B68(hero->ops->f4C(hero), D_00171BC0.f1E + 1);
        if (D_0021EE54 == 0 && D_0021EE58 == 1) {
            func_00497B68(0, D_00171BC0.f1E + 1);
            func_00497B68(1, D_00171BC0.f1E + 1);
        }
    }
    if (hit->damage != 0.0f) {
        s32 damage = hit->damage;

        if (hero->index < 2)
            D_0020B500[hero->index].damage += damage;
    }
    if (D_00220C58 != 0 && !func_00518C90(hero, source, hit8) && !hit8)
        return 0;
    if (hero->b2E04 && (hit->flags & 0x200)) {
        hero->b2E04 = 0;
        hero->f2E7C = hero->f2E00;
    }
    {
        Moby *src = hit->source;
        s32 ok = 1;
        u32 weapon;

        hero->f2DF4 = src;
        if (hero->local) {
            ok = 0;
        } else if (hero->f2E7C == 5 && !(hit->flags & 0x80000)) {
            s32 carried = carried_by_vehicle(src);

            if (!hero->local && carried)
                ok = 0;
        }
        hero->b2ED5 = -1;
        if (hero->f2E7C == 4 && hero->f2DF4 != 0 && hero->f2DF4->classId == 0x108C) {
            Owner *owner;

            team = hero->f2DF4->team;
            owner = func_00512138(hero->f2E78);
            if (owner != 0 && !((owner->mask & D_00220C28) >> D_00220C20) && owner->local)
                hero->b2ED5 = team;
        }
        weapon = hero->f2E7C;
        if (weapon < 0x14) {
            u32 kind = func_00547E88(weapon);
            if (kind < 9)
                D_00354630.count[hero->index][kind]++;
        }
        hero->h410 = 0xB4;

        if (hit != 0 && (hit->flags & 0x80)) {
            WeaponData data = *func_0054B068(7);
            s32 time;

            time = hero->h414;
            if (time < ((data.f26 + 0x12) * 5 + 2) / 6)
                time = ((data.f26 + 0x12) * 5 + 2) / 6;
            hero->h414 = time;
            hero->f2DFC = root_of(hit->source);
            hero->f2E00 = hero->f2E7C;
        }
        if (hit != 0 && (hit->flags & 0x20000)) {
            hero->h41A = hero->h41A < 0x32 ? 0x32 : hero->h41A;
        }
        if (hit != 0 && (hit->flags & 0x800000)) {
            hero->h416 = hero->h416 < 0x12C ? 0x12C : hero->h416;
        }
        if (!hit8 && ok)
            return 0;
    }
    record = func_00476F70(hero->moby);
    if (hit != 0 && (hit->flags & 0x400) && hit->damage >= hero->health) {
        if (hero->local) {
            if (hero->f2F18 == 0 || (hero->f2F18 == 5 && hero->f2EF4 != 0 && hero->f2EF4->f2DC == 2)) {
                hero->h39C = 0x27;
                switch (func_001633D8() % 4) {
                case 0:
                    if (func_0053DDA0(hero, 5, 0) || func_0053DDA0(hero, 7, 0) || func_0053DDA0(hero, 8, 0)
                        || func_0053DDA0(hero, 9, 0))
                        goto done;
                    send_death(hero, 5);
                    break;
                case 1:
                    if (func_0053DDA0(hero, 5, 0) || func_0053DDA0(hero, 7, 0) || func_0053DDA0(hero, 8, 0)
                        || func_0053DDA0(hero, 9, 0))
                        goto done;
                    send_death(hero, 7);
                    break;
                case 2:
                    if (func_0053DDA0(hero, 5, 0) || func_0053DDA0(hero, 7, 0) || func_0053DDA0(hero, 8, 0)
                        || func_0053DDA0(hero, 9, 0))
                        goto done;
                    send_death(hero, 8);
                    break;
                case 3:
                    if (func_0053DDA0(hero, 5, 0) || func_0053DDA0(hero, 7, 0) || func_0053DDA0(hero, 8, 0)
                        || func_0053DDA0(hero, 9, 0))
                        goto done;
                    send_death(hero, 9);
                    break;
                }
            }
        }
    done:
        record->pad36[0x3C - 0x36] = 1;
        return 0;
    }
    if (!hit8 && extra) {
        func_00513880(hero, hit->damage);
        hero->f2E80 = amount;
        return 0;
    }
    special = 0;
    if (hero->f2E7C == 5)
        special = lacks(hit->flags, 0x80000);
    if (hero->type == 0xF) {
        hero->f534 = hit;
        hero->h4FE = 1;
        return 0;
    }
    if (!apply)
        return 1;
    func_00514048(hero);
    partial = 0;
    big = 0;
    stop = 0;
    if (hit->flags2 & 1) {
        push = hit->pos.q;
        if (vu0_load_f(&hit->pos.f[3]) == 5627.9248f)
            big = 1;
    } else if (hit->source != 0) {
        push = vu0_sub_xyz(hero->pos, hit->source->pos);
    } else {
        push_back(hero, &push);
    }
    if (hero->state == 0x37)
        hero->moby->flags &= 0x7FFF;
    if (hero->state == 0x98 && !(hit->flags & 8)) {
        Hit *q = queued_hit(hero->moby, 1, 0);
        if (q != 0) {
            func_00513880(hero, q->damage);
            func_00439288(0x12, hero->pad2F00);
        }
        if (hero->health == 0.0f)
            hero->ops->f3C(hero, 0x16, 1, 0, 1);
        hero->h39C = 0x27;
        if (hero->h3DA == 0)
            hero->h3DA = 0xF;
        func_00520E68(hero, 0x14, 0);
        return 0;
    }
    if (hero->type == 0x12) {
        Hit *q = queued_hit(hero->moby, 1, 1);
        if (!((hero->f2E7C == 3 && (q == 0 || (s32)q->damage < 2))
              || (!hero->local && special && hero->state == 0x7D))) {
            hero->ops->f3C(hero, 0x74, 1, 0, 1);
        } else {
            partial = 1;
            func_00513880(hero, q->damage);
            func_00439288(0x12, hero->pad2F00);
            hero->moby->hit = 0xFF;
        }
    } else if (hero->type == 0x11) {
        Hit *q = queued_hit(hero->moby, 1, 1);
        if (!((hero->f2E7C == 3 && (q == 0 || (s32)q->damage < 2))
              || (!hero->local && special && hero->state == 0x7D))) {
            hero->ops->f3C(hero, 0x75, 1, 0, 1);
        } else {
            partial = 1;
            func_00513880(hero, q->damage);
            func_00439288(0x12, hero->pad2F00);
            hero->moby->hit = 0xFF;
        }
    } else if (hit->flags & 8) {
        hero->ops->f3C(hero, 0x8E, 1, 0, 1);
        hero->h3BA = 0xA7;
    } else {
        Hit *q = queued_hit(hero->moby, 1, 1);
        if (!((hero->f2E7C == 3 && (q == 0 || (s32)q->damage < 2))
              || (!hero->local && special && hero->state == 0x7D))) {
            if ((hero->state != 0x37 && D_0021EE54 == 1 && source != 0 && source->classId == 0x1095)
                || (source != 0 && source->classId == 0x23FA && 0.0f < (f32)hero->h39C)
                || (hit->flags & 0x200)) {
                if (hero->state == 0x1D && hero->local)
                    func_0043DF68(0x1E, *hero->f2EFC, 0, 0.5f, 1.0f, 1.0f);
                func_00513880(hero, q->damage);
                partial = 1;
                hero->moby->hit = 0xFF;
                push = (vu0_q)0;
                if (!(hit->flags & 0x200)) {
                    hero->h39C = 0x27;
                    func_00439288(0x12, hero->pad2F00);
                } else {
                    func_00439288(3, hero->pad2F00);
                }
            } else if (hero->state != 0x91 && (f32)hero->h39C <= 0.0f) {
                hero->ops->f3C(hero, 0x16, 1, 0, 1);
            } else {
                Moby *t;

                func_00513880(hero, q->damage);
                t = q->source;
                if (t != 0 && t->classId == 0x1095)
                    hero->h39C = 0x27;
                else
                    hero->h39C = 8;
            }
        } else {
            partial = 1;
            func_00513880(hero, q->damage);
            func_00439288(0x12, hero->pad2F00);
            hero->moby->hit = 0xFF;
        }
    }
    if (hero->state == 0x8E) {
        push = (vu0_q)0;
        stop = 1;
    } else {
        f32 gravity = D_0021DE7C.rate;
        f32 side = gravity * 3.3f * hero->scale;
        f32 up = gravity * 1.7f * hero->scale;

        if (hero->b437)
            side = 0.0f;
        func_00518C08(hero, &push, side, up, big);
        if (big && hit->type == 4 && hero->f2FB4 == 0)
            func_00525FB8(hero, &push, &push, 2.0f);
    }
    if (partial)
        push = (vu0_q)0;
    if (D_0021EE54 == 0) {
        hero->vel.q = push;
        hero->vel2.q = push;
        hero->vel.q = func_004FF0F0(hero->vel.q, scaled(D_0021DE7C.rate, 3.3f, hero->scale));
        hero->vel2.q = func_004FF0F0(hero->vel2.q, scaled(D_0021DE7C.rate, 3.3f, hero->scale));
    } else if (0.0f < hero->health) {
        hero->vel.q = vu0_add_xyz(hero->vel.q, push);
        hero->vel2.q = vu0_add_xyz(hero->vel2.q, push);
        if (!partial) {
            hero->vel.q = func_004FF0F0(hero->vel.q, scaled(D_0021DE7C.rate, 3.3f, hero->scale));
            hero->vel2.q = func_004FF0F0(hero->vel2.q, scaled(D_0021DE7C.rate, 3.3f, hero->scale));
        }
    }
    if (hero->local && !special)
        hero->ops->f40(hero, &push, stop, team, partial);
    func_00477F78(hero->moby, &hero->f2EBC);
    return 1;
}
