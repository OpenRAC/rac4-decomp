#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Type2 {
    u8 pad0[0x46];
    u8 f46;
} Type2;

typedef struct Type1 {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[3];
    Type2 *f24;
    u8 pad28[0x90];
    struct Type1 *fB8;
    s16 fBC;
    u8 fBE;
} Type1;

typedef struct Type3 {
    u8 pad0[0x2C];
    u16 f2C;
} Type3;

struct Type4;

typedef struct Type5 {
    u8 pad0[0x1C];
    s32 (*f1C)(struct Type4 *, s32);
    s32 (*f20)(struct Type4 *);
} Type5;

typedef struct Type4 {
    u8 pad0[0x14];
    Type5 *f14;
} Type4;

extern s32 is_online_game;
extern s32 D_0021EE58;

void *func_00476690(void *object);
s32 func_00510CA8(void *object);
void *class_vtable_get(s32 object_class, s32 selector, s32 unused);
s32 func_005112C8(s32 arg0);
s32 func_00478000(void *arg0);

/* The last of the fB8 parent links from o, following at most eight of them. */
#define TOP(o) \
    ((o)->fB8 != NULL \
     ? ((o)->fB8->fB8 != NULL \
        ? ((o)->fB8->fB8->fB8 != NULL \
           ? ((o)->fB8->fB8->fB8->fB8 != NULL \
              ? ((o)->fB8->fB8->fB8->fB8->fB8 != NULL \
                 ? ((o)->fB8->fB8->fB8->fB8->fB8->fB8 != NULL \
                    ? ((o)->fB8->fB8->fB8->fB8->fB8->fB8->fB8 != NULL \
                       ? ((o)->fB8->fB8->fB8->fB8->fB8->fB8->fB8->fB8 != NULL ? (o)->fB8->fB8->fB8->fB8->fB8->fB8->fB8->fB8 : (o)->fB8->fB8->fB8->fB8->fB8->fB8->fB8) \
                       : (o)->fB8->fB8->fB8->fB8->fB8->fB8) \
                    : (o)->fB8->fB8->fB8->fB8->fB8) \
                 : (o)->fB8->fB8->fB8->fB8) \
              : (o)->fB8->fB8->fB8) \
           : (o)->fB8->fB8) \
        : (o)->fB8) \
     : (o))

/* Returns whether the weapon of player arg0 can damage the moby `moby`: rules out some classes and
   owners and asks the moby's unit (unit, looked up when NULL). Single player and multiplayer
   (`is_online_game` is 1, probably) differ. */
s32 func_00415808__pal(s32 player_index, Type1 *moby, Type4 *unit)
{
    Type3 *info;
    Type2 *rec;
    s32 value;

    if (moby == NULL) {
        return 0;
    }
    if (is_online_game == 0) {
        info = func_00476690(moby);
        if (info != NULL && (info->f2C & 0x78)) {
            return 1;
        }
        if (is_online_game == 0 && D_0021EE58 == 1 && func_00510CA8(moby) != 0) {
            return 0;
        }
        if (moby->fBC == 0x2722) {
            return 1;
        }
        if (moby->fBC == 0x2736 && moby->fB8 != NULL &&
            moby->fB8->f20 != 0xFE && moby->fB8->f20 != 0xFD) {
            return 1;
        }
        if (moby->fBC == 0x2738 && moby->fB8 != NULL &&
            moby->fB8->f20 != 0xFE && moby->fB8->f20 != 0xFD) {
            return 1;
        }
        if (moby->fBC == 0x2737 && TOP(moby) != NULL &&
            TOP(moby)->f20 != 0xFE && TOP(moby)->f20 != 0xFD) {
            return 1;
        }
        if (class_vtable_get(moby->fBC, 6, 0xD0) != NULL) {
            return 0;
        }
    }
    if (moby->fBC == 0x2077) {
        return 0;
    }
    if (unit == NULL) {
        unit = (Type4 *)func_005112C8((s32)moby);
        if (unit == NULL) {
            if (is_online_game == 1) {
                if (player_index == 0 && (moby->fBE & 8)) {
                    return 1;
                }
                if (player_index != 1 || !(moby->fBE & 0x10)) {
                    return 0;
                }
                return 1;
            }
            if (moby != NULL) {
                rec = moby->f24;
                if (rec != NULL && rec->f46 == 5) {
                    return 1;
                }
            }
            return 0;
        }
    }
    if (unit->f14->f1C(unit, player_index) != 0) {
        return 0;
    }
    if (func_00478000(moby) != 0) {
        return 0;
    }
    if (class_vtable_get(moby->fBC, 6, 0xD0) != NULL && unit->f14->f20(unit) == 10) {
        return 0;
    }
    return 1;
}
