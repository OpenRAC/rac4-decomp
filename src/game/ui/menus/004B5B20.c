#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 pause_menu_states[];
extern s32 control_layout[];
extern s32 camera_invert_pitch[];
extern char D_0021F820[];
extern void *local_hero_get(s32);
extern const char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);

s32 D_0021F830 = 0x192;
s32 D_0021F834 = 0x193;

/* Resolve grouped values and invoke the format handler. */
void func_004B5B20(s32 arg0)
{
    s32 item = arg0 * 0x1F8 + (s32)pause_menu_states;
    s32 state = (s32)local_hero_get(arg0);
    char *format = D_0021F820;
    s32 index;
    s32 value;
    const char *first;
    const char *second;
    s32 entry;
    item += 0x94;
    index = *(s32 *)(state + 0x2F10) * 4;
    value = control_layout[index / 4];
    first = text_get(0x3161);
    entry = *(s32 *)((s32)camera_invert_pitch + value * 0x28 + index);
    second = text_get(*(s32 *)((s32)&D_0021F830 + entry * 4));
    libc_sprintf((char *)item, format, first, second);
}
