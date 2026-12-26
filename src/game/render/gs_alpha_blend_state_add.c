#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gs_alpha_blend_add_packet[];
extern volatile void *display_list_cursor;

/* Initialize structure at `display_list_cursor` with pointers and constants */
void gs_alpha_blend_state_add(void) {
    *(s32 *)display_list_cursor = 0x30000004;
    *(s32 *)((u8 *)display_list_cursor + 0x4) = (s32)&gs_alpha_blend_add_packet[0];
    *(s32 *)((u8 *)display_list_cursor + 0x8) = 0;
    *(s32 *)((u8 *)display_list_cursor + 0xC) = 0x50000004;
    display_list_cursor = (void *)((u8 *)display_list_cursor + 0x10);
}
