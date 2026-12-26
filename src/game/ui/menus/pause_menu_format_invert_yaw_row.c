#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 pause_menu_states[];
extern s32 control_layout[];
extern s32 camera_invert_yaw[];
extern char pause_menu_row_format[];
extern void *local_hero_get(s32);
extern const char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);

s32 pause_menu_invert_yaw_text_ids = 0x192;
s32 D_0021F82C = 0x193;

/* Resolve grouped values and invoke the format handler. */
void pause_menu_format_invert_yaw_row(s32 arg0)
{
    s32 item = arg0 * 0x1F8 + (s32)pause_menu_states;
    s32 state = (s32)local_hero_get(arg0);
    char *format = pause_menu_row_format;
    s32 index;
    s32 value;
    const char *first;
    const char *second;
    s32 entry;
    item += 0x54;
    index = *(s32 *)(state + 0x2F10) * 4;
    value = control_layout[index / 4];
    first = text_get(0x3160);
    entry = *(s32 *)((s32)camera_invert_yaw + value * 0x28 + index);
    second = text_get(*(s32 *)((s32)&pause_menu_invert_yaw_text_ids + entry * 4));
    libc_sprintf((char *)item, format, first, second);
}
