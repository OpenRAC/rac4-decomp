#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef s32 (*Callback)(s32);

typedef struct {
    u8 unknown0[0x10];
    s32 value;
    u8 tail[0x1E4];
} State;
extern State pause_menu_states[];
extern void func_004A0F28(s32, s32);
extern void pause_menu_clear_items(s32);
extern char *func_0045E850(s32);
extern void pause_menu_add_item(s32, const char *, Callback, s32);
extern void pause_menu_show_list(s32, Callback, const char *);
extern s32 func_004B8128(s32);
extern s32 func_004B8230(s32);
extern s32 func_004B7B98(s32);

/* Fills and opens the fifth pause menu page with two entries and a return entry. */
void func_004B7778(s32 index)
{
    func_004A0F28(index, pause_menu_states[index].value);
    pause_menu_clear_items(index);
    pause_menu_add_item(index, func_0045E850(0x1CF), func_004B8128, 1);
    pause_menu_add_item(index, func_0045E850(0x2387), func_004B8230, 1);
    pause_menu_add_item(index, func_0045E850(0x362D), func_004B7B98, 1);
    pause_menu_show_list(index, func_004B7B98, func_0045E850(0x106));
}
