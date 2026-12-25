#include "common.h"
#include "names/pal/game.h"
/* Returns how many of a weapon's ten slots hold an alpha mod of the given kind. */
s32 alpha_mod_installed_count(const u8 *inventory, s32 weapon, s32 mod)
{
    s32 count;
    s32 i;
    const u8 *position; u32 address;
    if (((u32)mod - 1U) >= 8U) return 0;
    address = (u32)inventory + 0xA44;
    position = (const u8 *)((u32)weapon * 0x44U + address);
    count = 0;
    i = 9;
    do {
        if (*position == mod) ++count;
        position += 4;
    } while (--i >= 0);
    return count;
}
