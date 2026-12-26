/* cflags: @divpad */
#include "common.h"
#include "pal/difficulty.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x8];
    f32 divisor;
    u8 pad0C[0x18];
} RateEntry;

extern const RateEntry turret_damage_difficulty_divisors[];
extern void func_0055EA58(u8 *object, s32 bone, u8 *out);
extern u8 *energy_bolt_spawn(u8 *object, s32 arg1, u8 *pos, s32 flags, s32 arg4, s32 arg5, s32 arg6, f32 value);

/* Spawns a projectile from joint barrel + 2 with a value divided by a difficulty factor, tags it
   when tag is not -1, and flips the barrel kept at vars+0x258. */
void turret_fire_projectile(u8 *moby, s32 arg1, s32 arg2, s32 barrel, s32 arg4, u32 tag)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 pos[16];
    f32 rate;
    s32 value;
    s32 flags;
    u8 *projectile;

    *(s32 *)(vars + 0x258) = barrel;
    func_0055EA58(moby, barrel + 2, pos);
    rate = turret_damage_difficulty_divisors[game_difficulty].divisor;
    value = (f32)vars[0x99] / rate;
    flags = 0x800;
    if (moby[0x20] == 6) {
        value = vars[0x98];
        flags = 1;
    }
    projectile = energy_bolt_spawn(moby, arg1, pos, flags, arg2, 1, arg4, (f32)value);
    if (projectile != 0 && tag != 0xFFFFFFFF) {
        *(s32 *)(projectile + 0x90) = tag;
    }
    *(s32 *)(vars + 0x258) ^= 1;
}
