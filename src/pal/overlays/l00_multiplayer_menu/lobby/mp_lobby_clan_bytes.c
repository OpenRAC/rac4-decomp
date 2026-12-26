/* cflags:  */
#include "common.h"
#include "names/pal/levels.h"
/* Ported from rac3-decomp's func_L39_006D8F98 (src/levels/39_multiplayer_menu/L39_006D8E90.c, GPL-3.0), the same code in both games. */

u32 mp_lobby_clan_bytes(u32 arg0);
/* Returns the bytes the clan object takes from the address, including alignment to 4. */
u32 mp_lobby_clan_bytes(u32 address) {
    u32 align = 4;
    u32 aligned = address;
    u32 rem = address % align;
    if (rem != 0) {
        aligned = address + (align - rem);
    }
    return aligned - address + 1384;
}
