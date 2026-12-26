#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern volatile void *display_list_cursor_short;

// Append a four-word record (tag | 0x30000000, word_a, 0, 0) at the write
// pointer `display_list_cursor_short` and advance the pointer by 0x10.
void vu1_add_data_ref(s32 word_a, s32 tag) {
    *(s32 *)display_list_cursor_short = tag | 0x30000000;
    *(s32 *)((u8 *)display_list_cursor_short + 4) = word_a;
    *(s32 *)((u8 *)display_list_cursor_short + 8) = 0;
    *(s32 *)((u8 *)display_list_cursor_short + 0xC) = 0;
    display_list_cursor_short = (void *)((u8 *)display_list_cursor_short + 0x10);
}
