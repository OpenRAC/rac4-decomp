#include "common.h"
#include "names/game_data.h"

extern s32 D_003D9F40[];
extern volatile void *display_list_cursor;

/* Initialize structure at `display_list_cursor` with pointers and constants */
void func_004E7BE8(void) {
    *(s32 *)display_list_cursor = 0x30000003;
    *(s32 *)((u8 *)display_list_cursor + 0x4) = (s32)&D_003D9F40[0];
    *(s32 *)((u8 *)display_list_cursor + 0x8) = 0;
    *(s32 *)((u8 *)display_list_cursor + 0xC) = 0x50000003;
    display_list_cursor = (void *)((u8 *)display_list_cursor + 0x10);
}
