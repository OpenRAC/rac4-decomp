#include "common.h"
#include "names/levels.h"

typedef struct T2 { char _p0[0x28C]; u8 f28C; char _p28D[0x32C - 0x28D]; u16 f32C; char _p32E[0x5F0 - 0x32E]; void *weapon_moby; } T2;
typedef struct T1 { char _p0[0xAC]; T2 *pvars; } T1;

extern int ball_damage_pushed_at_joint(f32, f32, f32, void *, int, int, int, int, int);

/* Calls `ball_damage_pushed_at_joint` on the linked moby twice, with slots 5 and 0, passing the pvar byte at
   +0x28C as a float; bit 0x1000 of pvars +0x32C selects 0x800 over 1. */
void bot_apply_weapon_joint_damage(T1 *moby) {
    T2 *pvars = moby->pvars;
    ball_damage_pushed_at_joint(0.5f, (f32)pvars->f28C, 1.0f, pvars->weapon_moby, 5, (pvars->f32C & 0x1000) ? 0x800 : 1, 0, 1, 0);
    ball_damage_pushed_at_joint(0.5f, (f32)pvars->f28C, 1.0f, pvars->weapon_moby, 0, (pvars->f32C & 0x1000) ? 0x800 : 1, 0, 1, 0);
}
