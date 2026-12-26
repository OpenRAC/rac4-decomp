#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x288];
    u8 x288;
    u8 x289;
    u8 damage;
    u8 pad28B[0x5F0 - 0x28B];
    s32 x5F0;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
} Moby;

typedef struct {
    u32 x0;
    u8 pad4[0xC];
} Info;

extern void sound_play_moby_pal(s32, s32, void *);
extern u128 turret_get_aim_position(Moby *);
extern void turret_get_barrel_pose(Moby *, s32, u128, u128 *, u128 *, s32, f32, f32);
extern void *shot_spawn(f32, u128 *, u128 *, Moby *, s32, Info *, s32, u32, f32);
extern void shot_set_kind_pal(void *, s32);
extern void shot_set_life_pal(void *, s32);
extern void flash_spawn(s32, u128, u128 *, s32, u32, u32, f32, f32, f32);

/* Plays sounds chosen by the moby class and fires a shot with a wider spread (about 10 and 30
   degrees) at the aim position, with its beam effect. Damage comes from pvars +0x28A. */
void turret_fire_spread_shot(Moby *moby) {
    Vars *pvars = moby->pvars;
    u128 a[1];
    u128 b[1];
    Info c;
    void *shot;

    if (moby->class_id == 0x26D1 || moby->class_id == 0x26D7) {
        sound_play_moby_pal(0xF, 0, moby);
    }
    if (moby->class_id == 0x26CF || moby->class_id == 0x26D3) {
        sound_play_moby_pal(0xE, 0, moby);
    } else {
        sound_play_moby_pal(6, 0, moby);
    }
    turret_get_barrel_pose(moby, 2, turret_get_aim_position(moby), a, b, 0, 0.17453292f, 0.52359879f);
    c.x0 = 0x80000000;
    shot = shot_spawn(16.0f, a, b, moby, 1, &c, -1, 0xFFFFFFFF, (f32)pvars->damage);
    if (shot != 0) {
        shot_set_kind_pal(shot, 4);
        shot_set_life_pal(shot, 0x53);
        flash_spawn(pvars->x5F0, a[0], b, -1, 0x84304080, 0x84304080, 0.5f, 1.0f, 1.25f);
    }
}
