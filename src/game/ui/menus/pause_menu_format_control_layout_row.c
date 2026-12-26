#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 pause_menu_states[];
extern s32 control_layout[];
extern char pause_menu_row_format[];
extern void *local_hero_get(s32);
extern const char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);

s32 pause_menu_control_layout_text_ids = 0x2F1B;
s32 D_0021F814 = 0x2F19;
s32 D_0021F818 = 0x2F1A;

/* Resolve indexed values and invoke the four-argument handler. */
void pause_menu_format_control_layout_row(s32 arg0)
{
    s32 item = arg0 * 0x1F8 + (s32)pause_menu_states;
    s32 state = (s32)local_hero_get(arg0);
    char *base = pause_menu_row_format;
    s32 index;
    s32 value;
    const char *first;
    const char *second;
    item += 0x14;
    index = *(s32 *)(state + 0x2F10);
    value = control_layout[index];
    first = text_get(0x315F);
    second = text_get(*(s32 *)((s32)&pause_menu_control_layout_text_ids + value * 4));
    libc_sprintf((char *)item, base, first, second);
}
