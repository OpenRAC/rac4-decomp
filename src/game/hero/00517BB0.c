#include "common.h"
#include "names/game_data.h"

typedef struct Guber Guber;
typedef struct {
    u8 pad0[0x1C];
    s32 (*f1C)(Guber *, s32);
} GuberTable;
struct Guber {
    s32 f0;
    u8 pad4[0x10];
    GuberTable *f14;
};
typedef struct {
    u8 pad0[0x3C];
    Guber *f3C;
    u8 pad40[0x58];
    s32 f98;
} Vars;
typedef struct Moby Moby;
struct Moby {
    u8 pad0[0xAC];
    Vars *fAC;
    u8 padB0[0x8];
    Moby *fB8;
    s16 fBC;
};
typedef struct {
    u8 pad0[0x2C];
    u8 f2C;
} Held;
typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad28[0x18];
} Entry;
typedef struct {
    u8 pad0[0x2E78];
    s32 f2E78;
    s32 f2E7C;
    u8 pad2E80[0x2EF0 - 0x2E80];
    Held *f2EF0;
    u8 pad2EF4[0x2F14 - 0x2EF4];
    s32 f2F14;
} Hero;

extern Entry damage_queue[];
extern Guber *func_00510FB8(Moby *);
extern Guber *func_005112C8(Moby *);

/* Records who hit the hero and by what; returns 0 when the hit must be ignored. */
s32 func_00517BB0(Hero *hero, Moby *moby, s32 keep_uid) {
    s32 found;
    Guber *guber;
    Guber *linked;
    Vars *vars;

    found = 0;
    if (moby != 0) {
        guber = func_00510FB8(moby);
    } else {
        guber = 0;
    }
    if (guber != 0) {
        if (guber->f14->f1C(guber, hero->f2F14) != 0) {
            if (keep_uid != 0) {
                hero->f2E78 = guber->f0;
            }
            return 0;
        }
        switch (moby->fBC) {
        case 0x20AB:
            hero->f2E7C = moby->fAC->f98;
            break;
        case 0x1096:
        case 0x1097:
            hero->f2E7C = 5;
            break;
        case 0x108C:
            hero->f2E7C = 4;
            break;
        case 0x1099:
            hero->f2E7C = 6;
            break;
        case 0x2106:
            hero->f2E7C = 0xF;
            break;
        case 0x108F:
            hero->f2E7C = 7;
            break;
        case 0x1095:
            hero->f2E7C = 2;
            break;
        case 0x1087:
            hero->f2E7C = 3;
            break;
        case 0x10A9:
            hero->f2E7C = 8;
            break;
        case 0x23FA:
            hero->f2E7C = 1;
            break;
        default:
            if (!((damage_queue + hero->f2EF0->f2C)->f24 & 0x200)) {
                hero->f2E7C = -1;
            }
            break;
        }
        hero->f2E78 = guber->f0;
    } else {
        while (moby != 0 && moby->fB8 != 0 && moby->fB8 != moby) {
            switch (moby->fBC) {
            case 0x108A:
                hero->f2E7C = 7;
                break;
            case 0x1094:
                hero->f2E7C = 2;
                break;
            case 0x1087:
                hero->f2E7C = 3;
                break;
            case 0x1096:
                hero->f2E7C = 5;
                break;
            case 0x1089:
                hero->f2E7C = 4;
                break;
            case 0x23FA:
                hero->f2E7C = 1;
                break;
            case 0x1098:
                hero->f2E7C = 6;
                break;
            case 0x10A9:
                hero->f2E7C = 8;
                break;
            case 0x108F:
                hero->f2E7C = 7;
                vars = moby->fAC;
                if (vars != 0) {
                    linked = vars->f3C;
                    if (linked != 0) {
                        found = 1;
                        if (linked->f14->f1C(linked, hero->f2F14) != 0) {
                            hero->f2E7C = -1;
                            return 0;
                        }
                        hero->f2E78 = vars->f3C->f0;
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
            moby = moby->fB8;
        }
        if (found != 0) {
            return 1;
        }
        guber = func_005112C8(moby);
        if (guber != 0) {
            if (guber->f14->f1C(guber, hero->f2F14) != 0) {
                if (keep_uid != 0) {
                    hero->f2E78 = guber->f0;
                }
                return 0;
            }
            hero->f2E78 = guber->f0;
        }
    }
    return 1;
}
