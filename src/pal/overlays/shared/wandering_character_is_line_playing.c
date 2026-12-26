#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern u8 wandering_character_line_table[];
extern u8 message_playback_state[];
extern s32 wandering_character_has_pending_line(void *object);
extern s32 message_index_find(s32 value);

/* Preserve separate native row, mask and comparison bases across the calls. */
s32 wandering_character_is_line_playing(void *object)
{
    u8 *inner = *(u8 **)((u8 *)object + 0xAC);
    u32 table;
    u32 global;
    u32 masks;
    s32 index;
    if (wandering_character_has_pending_line(object) == 0) return 0;
    table = (u32)wandering_character_line_table;
    global = (u32)message_playback_state;
    masks = table + 0x14;
    index = 0;
    do {
        u32 address = index * 4;
        s32 value;
        address += *(u32 *)(inner + 0x380) * 0x18;
        address += table;
        value = *(s32 *)address;
        if (value != -1 && *(s32 *)(global + 0xC) == message_index_find(value)) {
            u32 maskOffset = *(u32 *)(inner + 0x380) * 0x18;
            s32 bits = *(s32 *)(maskOffset + masks);
            if ((bits >> index) & 1) return 1;
        }
        index++;
    } while (index < 3);
    return 0;
}
