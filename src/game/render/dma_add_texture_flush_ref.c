#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gs_texture_flush_packet[];
extern volatile void *display_list_cursor_short;

/* Initialize structure at `display_list_cursor_short` with pointers and constants */
void dma_add_texture_flush_ref(void) {
    *(s32 *)display_list_cursor_short = 0x30000003;
    *(s32 *)((u8 *)display_list_cursor_short + 0x4) = (s32)&gs_texture_flush_packet[0];
    *(s32 *)((u8 *)display_list_cursor_short + 0x8) = 0;
    *(s32 *)((u8 *)display_list_cursor_short + 0xC) = 0x50000003;
    display_list_cursor_short = (void *)((u8 *)display_list_cursor_short + 0x10);
}
