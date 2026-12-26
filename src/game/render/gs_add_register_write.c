#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 D_002206F8 = 0;
extern char *display_list_cursor;

/* Appends a GS register write to the DMA list, opening the packet header first unless D_002206F8
   is set. */
void gs_add_register_write(s32 register_id, u64 value, s32 unused)
{
    if (!D_002206F8) {
        *(u32 *)(display_list_cursor + 0) = 0x10000002u;
        *(u32 *)(display_list_cursor + 4) = 0;
        *(u32 *)(display_list_cursor + 8) = 0;
        *(u32 *)(display_list_cursor + 12) = 0x50000002u;
        *(u32 *)(display_list_cursor + 16) = 0x8001;
        *(u32 *)(display_list_cursor + 20) = 0x10000000;
        *(u32 *)(display_list_cursor + 24) = 14;
        *(u32 *)(display_list_cursor + 28) = 0;
        display_list_cursor += 32;
    }
    *(u64 *)display_list_cursor = value;
    *(s32 *)(display_list_cursor + 8) = register_id;
    *(u32 *)(display_list_cursor + 12) = 0;
    display_list_cursor += 16;
}
