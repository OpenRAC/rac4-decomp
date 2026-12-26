#include "common.h"
#include "names/game.h"

extern s32 weapon_get_omega_mod(s32, s32);

/* Calls `weapon_get_omega_mod` with both arguments, then returns byte 0xA40 of entry i (0x44 bytes each) of base. */
u8 weapon_get_special_mod(s32 base, s32 i)
{
    weapon_get_omega_mod(base, i);
    return *(u8 *)(base + i * 0x44 + 0xA40);
}
