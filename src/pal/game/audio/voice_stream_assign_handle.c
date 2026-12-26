#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u8 voice_streams[];
u16 voice_stream_next_serial = 0;

/* Stamps the 0x50-byte record at a1 with the serial counter and its index in `voice_streams`, advances the counter modulo 0xFFFE and returns the stamp. */
u32 voice_stream_assign_handle(s32 unused, u8 *a1)
{
    u16 serial = voice_stream_next_serial;
    u32 stamp;

    *(u16 *)(a1 + 0x10) = serial;
    stamp = (serial << 16) | (((u32)a1 - (u32)voice_streams) / 0x50);
    *(u32 *)(a1 + 0x18) = stamp;
    voice_stream_next_serial++;
    voice_stream_next_serial %= 0xFFFE;
    return stamp;
}
