#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Type2 {
    u8 pad0[0x46];
    u8 f46;
} Type2;

typedef struct DamageTargetMoby {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[3];
    Type2 *class_info;
    u8 pad28[0x90];
    struct DamageTargetMoby *parent;
    s16 class_id;
    u8 fBE;
} DamageTargetMoby;

typedef struct Type3 {
    u8 pad0[0x2C];
    u16 damage_flags;
} Type3;

struct MobyUnit;

typedef struct MobyUnitMethods {
    u8 pad0[0x1C];
    s32 (*f1C)(struct MobyUnit *, s32);
    s32 (*f20)(struct MobyUnit *);
} MobyUnitMethods;

typedef struct MobyUnit {
    u8 pad0[0x14];
    MobyUnitMethods *methods;
} MobyUnit;

extern s32 is_online_game;
extern s32 D_0021EE58;

void *moby_get_damage_vars(void *object);
s32 func_00510CA8(void *object);
void *class_vtable_get(s32 object_class, s32 selector, s32 unused);
s32 moby_get_guber_ntsc(s32 arg0);
s32 moby_is_crate(void *arg0);

/* The last of the fB8 parent links from o, following at most eight of them. */
#define TOP(o) \
    ((o)->parent != NULL \
     ? ((o)->parent->parent != NULL \
        ? ((o)->parent->parent->parent != NULL \
           ? ((o)->parent->parent->parent->parent != NULL \
              ? ((o)->parent->parent->parent->parent->parent != NULL \
                 ? ((o)->parent->parent->parent->parent->parent->parent != NULL \
                    ? ((o)->parent->parent->parent->parent->parent->parent->parent != NULL \
                       ? ((o)->parent->parent->parent->parent->parent->parent->parent->parent != NULL ? (o)->parent->parent->parent->parent->parent->parent->parent->parent : (o)->parent->parent->parent->parent->parent->parent->parent) \
                       : (o)->parent->parent->parent->parent->parent->parent) \
                    : (o)->parent->parent->parent->parent->parent) \
                 : (o)->parent->parent->parent->parent) \
              : (o)->parent->parent->parent) \
           : (o)->parent->parent) \
        : (o)->parent) \
     : (o))

/* Returns whether the weapon of player arg0 can damage the moby `moby`: rules out some classes and
   owners and asks the moby's unit (unit, looked up when NULL). Single player and multiplayer
   (`is_online_game` is 1, probably) differ. */
s32 func_00415808__pal(s32 player_index, DamageTargetMoby *moby, MobyUnit *unit)
{
    Type3 *info;
    Type2 *rec;
    s32 value;

    if (moby == NULL) {
        return 0;
    }
    if (is_online_game == 0) {
        info = moby_get_damage_vars(moby);
        if (info != NULL && (info->damage_flags & 0x78)) {
            return 1;
        }
        if (is_online_game == 0 && D_0021EE58 == 1 && func_00510CA8(moby) != 0) {
            return 0;
        }
        if (moby->class_id == 0x2722) {
            return 1;
        }
        if (moby->class_id == 0x2736 && moby->parent != NULL &&
            moby->parent->f20 != 0xFE && moby->parent->f20 != 0xFD) {
            return 1;
        }
        if (moby->class_id == 0x2738 && moby->parent != NULL &&
            moby->parent->f20 != 0xFE && moby->parent->f20 != 0xFD) {
            return 1;
        }
        if (moby->class_id == 0x2737 && TOP(moby) != NULL &&
            TOP(moby)->f20 != 0xFE && TOP(moby)->f20 != 0xFD) {
            return 1;
        }
        if (class_vtable_get(moby->class_id, 6, 0xD0) != NULL) {
            return 0;
        }
    }
    if (moby->class_id == 0x2077) {
        return 0;
    }
    if (unit == NULL) {
        unit = (MobyUnit *)moby_get_guber_ntsc((s32)moby);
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
                rec = moby->class_info;
                if (rec != NULL && rec->f46 == 5) {
                    return 1;
                }
            }
            return 0;
        }
    }
    if (unit->methods->f1C(unit, player_index) != 0) {
        return 0;
    }
    if (moby_is_crate(moby) != 0) {
        return 0;
    }
    if (class_vtable_get(moby->class_id, 6, 0xD0) != NULL && unit->methods->f20(unit) == 10) {
        return 0;
    }
    return 1;
}
