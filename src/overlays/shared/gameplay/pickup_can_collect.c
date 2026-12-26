#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_00411938(void *p);
extern s32 pickup_gives_weapon(void *p);
extern s32 pickup_is_variable_weapon(u8 *p);
extern s32 pickup_is_health(u8 *p);
extern s32 func_L41_004114C8(u8 *p);
extern s32 is_multiplayer;
extern u8 *match_rules;

/* Returns 1 when the hero may collect the pickup: the hero is alive and free to act, and for a
   health pickup is below maximum health (never for team 1 under one game setting). */
s32 pickup_can_collect(u8 *hero, u8 *pickup) {
    s32 result = 0;
    long flag;
    s32 t;
    u8 *p;
    s32 r;

    if (func_00411938(pickup) != 0) {
        goto done;
    }
    if (*(s32 *)(hero + 0x25D4) == 0x14) {
        goto done;
    }
    flag = 0;
    p = *(u8 **)(hero + 0x2EFC);
    if (p != NULL) {
        if (p[0x27B] != 0) {
            t = *(s32 *)(hero + 0x25CC) == 0x31;
            flag = t;
        }
    }
    if ((flag & 0xFF) != 0) {
        goto done;
    }
    if (*(s32 *)(hero + 0x25CC) == 0x31) {
        goto done;
    }
    if (!(*(f32 *)(hero + 0x2E20) > 0.0f)) {
        goto done;
    }
    if (pickup_gives_weapon(pickup) != 0) {
        result = 1;
        goto done;
    }
    if (pickup_is_variable_weapon(pickup) != 0) {
        result = 1;
        goto done;
    }
    if (pickup_is_health(pickup) != 0) {
        r = 1;
        if (!(*(f32 *)(hero + 0x2E20) < *(f32 *)(hero + 0x2F24))) {
            r = 0;
        }
        result = r;
        if (is_multiplayer != 1) {
            goto done;
        }
        if (match_rules[0x32] == 0) {
            goto done;
        }
        if (*(s32 *)(hero + 0x2F14) == 1) {
            result = 0;
        }
        goto done;
    }
    result = func_L41_004114C8(pickup) != 0;
done:
    return result;
}
