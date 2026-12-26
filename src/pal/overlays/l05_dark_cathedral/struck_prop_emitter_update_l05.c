#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct HitRecord {
    u8 pad0[0x3C];
    u8 *moby;
} HitRecord;

extern HitRecord damage_queue[];
extern f32 D_00222A8C;
extern s32 D_00222A20;
extern void func_00474368(u8 *, s32, s32);
extern u8 *moby_damage_get(u8 *, s32, s32);
extern s32 rand_below_pal(s32);
extern u128 vector_limit_length(u128, f32);
extern u128 moby_local_to_world(u8 *, u128, f32, f32, f32);
extern void effect_spawn_spark_burst(u8 *, u128, u128, f32, f32, f32, s32, s32, s32, s32, s32);
extern s16 sound_play_moby_pal(s32, s32, u8 *);

/* Update of a prop that waits for a hit from a damage source of class 0x24E0, then changes to
   state 2 and now and then emits an effect and a sound above itself. */
void struck_prop_emitter_update_l05(u8 *moby) {
    u128 pos[1];
    u128 velocity;
    u8 *damage;

    switch (moby[0x20]) {
    case 0:
        func_00474368(moby, 1, -1);
        break;
    case 1:
        if (moby[0x2C] == 0xFF || (&damage_queue[0] + moby[0x2C])->moby != moby) {
            damage = 0;
        } else {
            damage = moby_damage_get(moby, 0x0FFFFFFF, 0);
        }
        if (damage != 0 && *(s16 *)(*(u8 **)(damage + 0x20) + 0xBC) == 0x24E0) {
            moby[0x30] = 0x20;
            *(u16 *)(moby + 0x32) = 0x20;
            func_00474368(moby, 2, -1);
        }
        moby[0x2C] = 0xFF;
        break;
    case 2:
        if (D_00222A8C < 0.9f) {
            if (rand_below_pal(10) == 0) {
                velocity = vector_limit_length(*(u128 *)(moby + 0xE0), 0.16000001f);
                pos[0] = moby_local_to_world(moby, pos[0], 0.0f, 0.0f, *(f32 *)(moby + 0x70) * 5.2f);
                effect_spawn_spark_burst((u8 *)&D_00222A20, pos[0], velocity, 0.1f, 0.14000001f, 0.0f, 3, 2, 30, 0x50A0A0, 0);
                sound_play_moby_pal(0, 0, moby);
            }
        }
        break;
    }
}
