#include "common.h"
#include "names/pal/game_data.h"

extern u8 voice_streams[];
u16 D_0021EC9C__pal = 0;

/* Stamps the 0x50-byte record at a1 with the serial counter and its index in `voice_streams`, advances the counter modulo 0xFFFE and returns the stamp. */
u32 func_0048B460(s32 unused, u8 *a1)
{
    u16 serial = D_0021EC9C__pal;
    u32 stamp;

    *(u16 *)(a1 + 0x10) = serial;
    stamp = (serial << 16) | (((u32)a1 - (u32)voice_streams) / 0x50);
    *(u32 *)(a1 + 0x18) = stamp;
    D_0021EC9C__pal++;
    D_0021EC9C__pal %= 0xFFFE;
    return stamp;
}
