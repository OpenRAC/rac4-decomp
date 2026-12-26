#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Guber Guber;
typedef struct {
    u8 pad0[0x1C];
    s32 (*f1C)(Guber *, s32);
} GuberVtable;
struct Guber {
    s32 id;
    u8 pad4[0x10];
    GuberVtable *vtable;
};
typedef struct {
    u8 pad0[0x3C];
    Guber *source_guber;
    u8 pad40[0x58];
    s32 f98;
} AttackerVars;
typedef struct Moby Moby;
struct Moby {
    u8 pad0[0xAC];
    AttackerVars *pvars;
    u8 padB0[0x8];
    Moby *parent;
    s16 class_id;
};
typedef struct {
    u8 pad0[0x2C];
    u8 damage_slot;
} HeroMoby;
typedef struct {
    u8 pad0[0x24];
    s32 flags;
    u8 pad28[0x18];
} DamageRecord;
typedef struct {
    u8 pad0[0x2E78];
    s32 attacker_uid;
    s32 hit_weapon;
    u8 pad2E80[0x2EF0 - 0x2E80];
    HeroMoby *moby;
    u8 pad2EF4[0x2F14 - 0x2EF4];
    s32 team;
} Hero;

extern DamageRecord damage_queue[];
extern Guber *func_00510FB8(Moby *);
extern Guber *moby_get_guber(Moby *);

/* Records who hit the hero and by what; returns 0 when the hit must be ignored. */
s32 hero_record_attacker(Hero *hero, Moby *moby, s32 keep_uid) {
    s32 found;
    Guber *guber;
    Guber *linked;
    AttackerVars *vars;

    found = 0;
    if (moby != 0) {
        guber = func_00510FB8(moby);
    } else {
        guber = 0;
    }
    if (guber != 0) {
        if (guber->vtable->f1C(guber, hero->team) != 0) {
            if (keep_uid != 0) {
                hero->attacker_uid = guber->id;
            }
            return 0;
        }
        switch (moby->class_id) {
        case 0x20AB:
            hero->hit_weapon = moby->pvars->f98;
            break;
        case 0x1096:
        case 0x1097:
            hero->hit_weapon = 5;
            break;
        case 0x108C:
            hero->hit_weapon = 4;
            break;
        case 0x1099:
            hero->hit_weapon = 6;
            break;
        case 0x2106:
            hero->hit_weapon = 0xF;
            break;
        case 0x108F:
            hero->hit_weapon = 7;
            break;
        case 0x1095:
            hero->hit_weapon = 2;
            break;
        case 0x1087:
            hero->hit_weapon = 3;
            break;
        case 0x10A9:
            hero->hit_weapon = 8;
            break;
        case 0x23FA:
            hero->hit_weapon = 1;
            break;
        default:
            if (!((damage_queue + hero->moby->damage_slot)->flags & 0x200)) {
                hero->hit_weapon = -1;
            }
            break;
        }
        hero->attacker_uid = guber->id;
    } else {
        while (moby != 0 && moby->parent != 0 && moby->parent != moby) {
            switch (moby->class_id) {
            case 0x108A:
                hero->hit_weapon = 7;
                break;
            case 0x1094:
                hero->hit_weapon = 2;
                break;
            case 0x1087:
                hero->hit_weapon = 3;
                break;
            case 0x1096:
                hero->hit_weapon = 5;
                break;
            case 0x1089:
                hero->hit_weapon = 4;
                break;
            case 0x23FA:
                hero->hit_weapon = 1;
                break;
            case 0x1098:
                hero->hit_weapon = 6;
                break;
            case 0x10A9:
                hero->hit_weapon = 8;
                break;
            case 0x108F:
                hero->hit_weapon = 7;
                vars = moby->pvars;
                if (vars != 0) {
                    linked = vars->source_guber;
                    if (linked != 0) {
                        found = 1;
                        if (linked->vtable->f1C(linked, hero->team) != 0) {
                            hero->hit_weapon = -1;
                            return 0;
                        }
                        hero->attacker_uid = vars->source_guber->id;
                    }
                }
                break;
            /* Classes that change nothing, as in the third game's version. The disc only
               shows the range 0x2580 to 0x2593; the other values are not known, only that
               there are more classes on both sides of it. */
            case 0x2700:
            case 0x2703:
            case 0x2400 ... 0x2410:
            case 0x2580 ... 0x2593:
                break;
            }
            if (found != 0) {
                return 1;
            }
            moby = moby->parent;
        }
        if (found != 0) {
            return 1;
        }
        guber = moby_get_guber(moby);
        if (guber != 0) {
            if (guber->vtable->f1C(guber, hero->team) != 0) {
                if (keep_uid != 0) {
                    hero->attacker_uid = guber->id;
                }
                return 0;
            }
            hero->attacker_uid = guber->id;
        }
    }
    return 1;
}
