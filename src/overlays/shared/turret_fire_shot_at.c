#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 shot_spawn(u128 *, u128 *, void *, s32, s32 *, s32, u32, f32, f32);
extern void shot_set_kind(s32, s32);
extern void shot_set_life(s32, s32);
extern void flash_spawn(s32, u128, s32, s32, u32, u32, f32, f32, f32);

/* Fires a shot from a given position along a given direction with damage from pvars +0x28B, then
   sets up the shot and its beam effect. */
void turret_fire_shot_at(u8 *moby, u128 position, u128 direction) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    u128 pos = position;
    u128 dir = direction;
    s32 mask = 0x80000000;
    s32 shot;

    shot = shot_spawn(&pos, &dir, moby, 1, &mask, -1, 0xFFFFFFFF, 10.0f, (f32)pvars[0x28B]);
    if (shot != 0) {
        shot_set_kind(shot, 4);
        shot_set_life(shot, 0x1E);
        flash_spawn(*(s32 *)(pvars + 0x5F0), pos, 0, -1, 0x84204080, 0x84204080, 0.5f, 1.0f, 1.25f);
    }
}
