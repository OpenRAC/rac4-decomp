#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 f0[0x3C];
    void *victim;
} DamageRecord;

typedef struct {
    u8 f0[8];
    f32 damage_scale;
    u8 fC[0x18];
} Type2;

extern void func_00591C70(void *object, s32 arg1);
extern s32 func_L00_005BC9B8(void *);
extern s32 func_L00_005E8F08(void *o, s32 a, s32 b);
extern void func_L00_005EB528(void *object, s32 a1, s32 a2, s32 a3);
extern void frame_queue_push(s32 arg0);
extern void func_L00_005F83B0(void *object, f32 *out, void *other);
extern s32 func_L00_0066D220(s32, s32, void *);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void target_list_update(void *p);
extern Type2 difficulty_scaling_table[];
extern DamageRecord hit_records_short[];
extern s32 game_difficulty;

/* Per-frame hit handling: takes incoming damage off the health at pvar 0xF0 (state 4 when it
   runs out) and stores the current target's position at pvar 0x2E0. Always returns 0. */
s32 popup_turret_handle_hit(u8 *moby) {
    u8 *pvars;
    u8 *target;
    u128 target_position;
    f32 damage;
    s32 hit;
    s32 target_index;

    pvars = *(u8 **)(moby + 0xAC);
    pvars[0x282] = 0;
    if (moby[0x20] == 9 || moby[0x20] == 7 || moby[0x20] == 4) {
        return 0;
    }
    pvars[0x2C6] = 0;
    func_L00_005BC9B8(pvars + 0x11A);
    if (moby[0x2C] == 0xFF || (hit_records_short + moby[0x2C])->victim != moby) {
        hit = 0;
    } else {
        hit = func_L00_005E8F08(moby, 0x0FFFFFFF, 0);
    }
    damage = 0.0f;
    func_L00_005F83B0(moby, &damage, (void *)hit);
    if (0.0f < damage) {
        if (moby[0x67] != 0) {
            func_L00_005EB528(moby, 1, 0, 0);
            *(f32 *)(pvars + 0xF0) = *(f32 *)(pvars + 0xF0) - damage * difficulty_scaling_table[game_difficulty].damage_scale;
            if (moby[0x67] == 3) {
                func_00591C70(moby, 5);
            }
            if (*(f32 *)(pvars + 0xF0) <= 0.0f) {
                moby_set_state_level(moby, 4, -1);
            } else {
                func_L00_0066D220(4, 0, moby);
            }
        }
    }
    moby[0x2C] = 0xFF;
    frame_queue_push((s32)moby);
    target_list_update(moby);
    if (moby[0x67] == 5) {
        return 0;
    }
    if (*(s32 *)(pvars + 0x60) != 0) {
        target_position = *(u128 *)(pvars + 0x50);
        pvars[0x2C6] = 1;
        *(u128 *)(pvars + 0x2E0) = target_position;
    } else {
        target_index = *(s32 *)(pvars + 0x74);
        if (target_index < 0) {
            return 0;
        }
        target = *(u8 **)(pvars + (target_index << 2) + 0xA0);
        if (target == 0) {
            return 0;
        }
        target_position = *(u128 *)(target + 0x10);
        pvars[0x2C6] = 1;
        *(u128 *)(pvars + 0x2E0) = target_position;
    }
    return 0;
}
