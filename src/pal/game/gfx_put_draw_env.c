#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef int Quad __attribute__((mode(TI)));

extern u8 *display_list_cursor;
extern Quad D_0021FFD0;

/* Appends a packet header, a template quadword and two data quadwords. */
void gfx_put_draw_env(void)
{
    u64 *packet;

    ((u32 *)display_list_cursor)[0] = 0x10000003;
    ((u32 *)display_list_cursor)[1] = 0;
    ((u32 *)display_list_cursor)[2] = 0;
    ((u32 *)display_list_cursor)[3] = 0x50000003;
    display_list_cursor += 16;
    *(Quad *)display_list_cursor = D_0021FFD0;
    display_list_cursor += 16;
    packet = (u64 *)display_list_cursor;
    packet[0] = 0x101;
    packet[1] = 0x80000000ULL;
    packet[2] = 0x8FE86FF8ULL;
    packet[3] = 0x8FE88FF8ULL;
    display_list_cursor += 32;
}
