#include "common.h"
#include "names/game.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad[0x1E4];
} Type1;

extern Type1 D_3098F0[];

extern s32 text_get(s32);
extern void func_004A01F0(s32 arg0, s32 arg1);
extern void pause_menu_clear_items(s32 arg0);
extern void pause_menu_add_item(s32 arg0, s32 arg1, void (*arg2)(), s32 arg3);
extern void pause_menu_show_list(s32 arg0, void (*arg1)(), s32 arg2);
extern void func_004B6CA8();
extern void func_004B7238();
extern void func_004B7340();

/* Fills and opens the fifth pause menu page with two entries and a return entry. */
void func_004B6888(s32 player) {
    func_004A01F0(player, D_3098F0[player].f10);
    pause_menu_clear_items(player);
    pause_menu_add_item(player, text_get(0x1CF), func_004B7238, 1);
    pause_menu_add_item(player, text_get(0x2387), func_004B7340, 1);
    pause_menu_add_item(player, text_get(0x362D), func_004B6CA8, 1);
    pause_menu_show_list(player, func_004B6CA8, text_get(0x106));
}
