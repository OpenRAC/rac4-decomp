#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x60];
    s32 group;
    u8 pad64[0x76 - 0x64];
    s16 f76;
    u8 pad78[0x281 - 0x78];
    u8 f281;
} TargetVars;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
} Vars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[0xAC - 0x31];
    void *vars;
    u8 padB0[0x100 - 0xB0];
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
} Hero;

typedef struct {
    f32 (*f0)(Moby *);
    s32 (*f4)(Moby *);
} Hook;

typedef struct {
    u16 count;
    u16 pad2;
    u32 time;
    u32 mask;
} Stat;

extern u32 D_0021DA70;
extern s32 current_level;
extern s32 D_0021E6F4;
extern s32 D_0021E6F8;
extern s32 D_0021EA98;
extern Moby *D_00222794;
extern s32 D_002227E0;
extern s16 *D_00288B60[];
extern Hero *D_00362C78[];
extern Stat message_records[];
extern Stat D_001F76C8[];

extern s32 message_request_once(s32, s32, s32);
extern s32 message_request_once_per_level(s16, s16, s32);
extern s32 message_request_once_after_delay(s32, s32, s32, s32);
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 func_00472518(vu0_q *, s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern s32 area_contains_point(vu0_q, s32);
extern void func_L01_0056FC88(s16, s32);
extern s32 message_request_if_not_shown(s16, s16, s32);

/* Counts one more showing of a hint and marks its time. */
static inline void stat_add(s32 id) {
    Stat *s = &message_records[id];

    if (s->count < 0xFFFF) {
        s->count++;
    }
    if (D_0021DA70 > s->time) {
        s->time = D_0021DA70;
    }
    s->mask = s->mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

/* The bit of the current level in the mask of a hint. */
static inline s32 level_bit(void) {
    return 1 << ((current_level - 1) % 20);
}

/* Sets a flag. */
static inline void mark(s32 *flag) {
    *flag = 1;
}

/* The object with a given number. */
static inline Moby *moby_at(s32 index) {
    return &D_00222794[index];
}

/* Whether a member of the target's group has been used. */
static inline s32 any_used(Moby *target) {
    s32 used = 0;
    s16 *p;
    TargetVars *tv = target->vars;

    for (p = D_00288B60[tv->group];
         (tv->group & 0xFF) != 0xFF && tv->group <= D_002227E0 && p != 0 &&
         (p[-1] >= 0 || p == D_00288B60[tv->group]);
         p++) {
        Moby *member = &D_00222794[*p & 0x7FFF];
        Hook *hook;

        if (member == 0) {
            break;
        }
        hook = class_vtable_get(0x26EB, 0x14, 8);
        if (hook != 0 && hook->f4 != 0 && hook->f4(member)) {
            used = 1;
        }
    }
    return used;
}

/* Whether an object is missing or destroyed. */
#define IS_GONE(target) ((target) == 0 || (target)->state == 0xFE || (target)->state == 0xFD)

/* Updates the hints of the level: shows each one when a player enters its area, and counts it as seen once its target
 * has been used or destroyed. */
void func_L02_00478960(Moby *moby) {
    Vars *vars = moby->vars;
    Hero *hero;
    s32 i;

    switch (moby->state) {
    case 0:
        moby->f30 = 0xFF;
        vars->f28 = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vars->f8 != -1 && vars->fC != -1) {
            Hook *hook = class_vtable_get(0x2075, 0x14, 8);

            if (hook != 0 && hook->f4 != 0 && hook->f4(&D_00222794[vars->f8]) && hook->f4(&D_00222794[vars->fC])) {
                message_request_once(0x2F92, 0x668, 2);
            } else if (hook != 0 && hook->f0 != 0 &&
                       (hook->f0(&D_00222794[vars->f8]) > 0.0f || hook->f0(&D_00222794[vars->fC]) > 0.0f)) {
                func_L01_0056FC88(0x2FBD, 1);
                func_L01_0056FC88(0x31FF, 1);
                stat_add(0x691);
                stat_add(0x706);
            }
        }
        if (vars->f4 != -1) {
            s32 i;
            Hero *hero;

            for (i = 0, hero = D_00362C78[0]; i < 10; hero = D_00362C78[++i]) {
                if (hero != 0 && func_00472518(&hero->pos, vars->f4, 0)) {
                    if (D_001F76C8[3].count == 0 || D_0021DA70 - D_001F76C8[3].time > 216000) {
                        message_request_if_not_shown(0x2F9C, 0x672, 2);
                    }
                }
            }
        }
        if (D_0021E6F4 == 0 && D_0021E6F8 == 0 && vars->f18 != -1 && D_0021EA98 == 1) {
            Hero *hero;

            for (i = 0, hero = D_00362C78[0]; i < 10; hero = D_00362C78[++i]) {
                if (hero != 0 && (vars->f28 != 0 || area_contains_point(hero->pos, vars->f18))) {
                    mark(&vars->f28);
                    if (!(message_records[0x706].mask & level_bit())) {
                        if (message_records[0x706].time == 0 || D_0021DA70 - message_records[0x706].time > 18000) {
                            if (D_0021DA70 > message_records[0x706].time) {
                                message_records[0x706].time = D_0021DA70;
                            }
                        } else if (D_0021DA70 - message_records[0x706].time > 600) {
                            message_request_once_per_level(0x2FBD, 0x691, 2);
                            message_request_once_per_level(0x31FF, 0x706, 2);
                        }
                    }
                }
            }
        }
        if (vars->f14 != -1 && vars->f20 != -1 && D_0021EA98 == 0) {
            for (i = 0, hero = D_00362C78[0]; i < 10; hero = D_00362C78[++i]) {
                if (hero != 0 && (vars->f28 != 0 || func_00472518(&hero->pos, vars->f14, 0))) {
                    mark(&vars->f28);
                    if (!(message_records[0x632].mask & level_bit())) {
                        if (message_records[0x632].time == 0 || D_0021DA70 - message_records[0x632].time > 18000) {
                            if (D_0021DA70 > message_records[0x632].time) {
                                message_records[0x632].time = D_0021DA70;
                            }
                        } else if (D_0021DA70 - message_records[0x632].time > 600) {
                            message_request_once_per_level(0x2F50, 0x632, 2);
                            if (D_0021E6F4 == 0 && D_0021E6F8 == 0) {
                                message_request_once_per_level(0x2F45, 0x627, 2);
                            }
                        }
                    }
                }
            }
        }
        if (vars->f20 != -1) {
            Moby *target = &D_00222794[vars->f20];

            if (target != 0) {
                TargetVars *tv = target->vars;

                if (tv != 0 && (IS_GONE(target) || tv->f281 == 0 || tv->f76 != 0)) {
                    func_L01_0056FC88(0x2F50, 1);
                    func_L01_0056FC88(0x2F45, 1);
                    stat_add(0x632);
                }
            }
        }
        if (vars->f10 != -1 && vars->f24 != -1 && D_0021EA98 == 6) {
            for (i = 0, hero = D_00362C78[0]; i < 10; hero = D_00362C78[++i]) {
                if (hero != 0 && (vars->f28 != 0 || func_00472518(&hero->pos, vars->f10, 0))) {
                    mark(&vars->f28);
                    if (!(message_records[0x7F1].mask & level_bit())) {
                        if (message_records[0x7F1].time == 0 || D_0021DA70 - message_records[0x7F1].time > 18000) {
                            if (D_0021DA70 > message_records[0x7F1].time) {
                                message_records[0x7F1].time = D_0021DA70;
                            }
                        } else if (D_0021DA70 - message_records[0x7F1].time > 600) {
                            if (D_0021E6F4 == 0 && D_0021E6F8 == 0) {
                                message_request_once_per_level(0x3460, 0x7F1, 2);
                            } else {
                                message_request_once_per_level(0x2F53, 0x634, 2);
                            }
                        }
                    }
                }
            }
        }
        if (vars->f24 != -1) {
            Moby *target = &D_00222794[vars->f24];

            if (target != 0) {
                TargetVars *tv = target->vars;

                if (tv != 0) {
                    s32 used = any_used(target);

                    if (IS_GONE(target) || used) {
                        func_L01_0056FC88(0x3460, 1);
                        func_L01_0056FC88(0x2F53, 1);
                        stat_add(0x7F1);
                    }
                }
            }
        }
        if (D_0021EA98 == 1 && vars->f1C != -1) {
            s32 i;

            for (i = 0, hero = D_00362C78[0]; i < 10; hero = D_00362C78[++i]) {
                if (hero != 0 && func_00472518(&hero->pos, vars->f1C, 0)) {
                    message_request_if_not_shown(0x2928, 0x29F, 2);
                }
            }
        }
        if (D_0021EA98 == 1 && vars->f0 != -1) {
            s32 i;

            for (i = 0, hero = D_00362C78[0]; i < 10; hero = D_00362C78[++i]) {
                if (hero != 0 && func_00472518(&hero->pos, vars->f0, 0)) {
                    message_request_once(0x2926, 0x29D, 2);
                }
            }
        }
        if (D_0021E6F4 == 0 && D_0021E6F8 == 0 && vars->f30 != -1) {
            s32 i;

            for (i = 0, hero = D_00362C78[0]; i < 10; hero = D_00362C78[++i]) {
                if (hero != 0 && func_00472518(&hero->pos, vars->f30, 0)) {
                    message_request_once_after_delay(0x2673, 0x27, 0x1A4, 2);
                }
            }
        }
        if (D_0021E6F4 == 0 && D_0021E6F8 == 0 && vars->f2C != -1 && moby_at(vars->f2C)->state == 2) {
            func_L01_0056FC88(0x2673, 1);
            stat_add(39);
        }
        break;
    }
}
