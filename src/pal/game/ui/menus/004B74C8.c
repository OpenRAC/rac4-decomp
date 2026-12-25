#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef void (*MenuCallback)(s32);

typedef struct {
    u8 pad00[8];
    s32 selection;
    u8 pad0C[0x1F8 - 0xC];
} MenuState;

extern MenuState pause_menu_states[];
extern s32 current_level;
extern char *func_0045E850(s32);
extern void func_004A0F28(s32, s32);
extern void pause_menu_clear_items(s32);
extern void pause_menu_add_item(s32, const char *, MenuCallback, s32);
extern void pause_menu_show_list(s32, MenuCallback, const char *);
extern void func_004B7AF0(s32);
extern void func_004B8180(s32);
extern void func_004B8288(s32);
extern void func_004B82E0(s32);
extern void func_004B8338(s32);
extern void func_004B8390(s32);
extern void func_004B83E8(s32);

static __inline__ s32 menuFlag(u8 enabled)
{
    return enabled != 0;
}

/* Fills and opens a pause menu page of seven entries; the first is disabled on levels 15 and 35. */
void func_004B74C8(s32 player)
{
    const char *label;

    func_004A0F28(player, pause_menu_states[player].selection);
    pause_menu_clear_items(player);
    label = func_0045E850(0x2383);
    pause_menu_add_item(player, label, func_004B82E0, menuFlag(current_level != 15 && current_level != 35));
    pause_menu_add_item(player, func_0045E850(0x3469), func_004B8180, 1);
    pause_menu_add_item(player, func_0045E850(0x31CE), func_004B8390, 1);
    pause_menu_add_item(player, func_0045E850(0x01C1), func_004B8288, 1);
    pause_menu_add_item(player, func_0045E850(0x139E), func_004B8338, 1);
    pause_menu_add_item(player, func_0045E850(0x31CF), func_004B83E8, 1);
    pause_menu_add_item(player, func_0045E850(0x362D), func_004B7AF0, 1);
    pause_menu_show_list(player, func_004B7AF0, func_0045E850(0x237C));
}
