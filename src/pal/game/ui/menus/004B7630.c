/* cflags: -Wuninitialized */
#include "pal/decomp.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef long long s128; typedef unsigned long long u128;

s32 func_0045E850(M2C_UNK);                         /* extern */
void func_004A0F28(s32, s32);                         /* extern */
void pause_menu_clear_items(s32);                         /* extern */
void pause_menu_add_item(s32, s32, s32, s32); /* extern */
typedef int (*Callback)();
M2C_UNK pause_menu_show_list(s32, Callback, s32);         /* extern */
extern u8 D_00171BE6[];
u8 D_0021F889 = 0;
typedef struct { u8 pad[12]; s32 value; u8 tail[488]; } Record;
extern Record pause_menu_states[];
extern int func_004B7B48();
extern int func_004B81D8();
extern int func_004B8448();
extern int func_004B84A8();
extern int func_004B8500();
extern int func_004B8558();

/* Fills and opens the fourth pause menu page; two entries are enabled only when D_00171BE6 or
   D_0021F889 is set. */
void func_004B7630(s32 player) {
    M2C_UNK unlocked;

    unlocked = 0;
    func_004A0F28(player, pause_menu_states[player].value);
    pause_menu_clear_items(player);
    pause_menu_add_item(player, func_0045E850(0x235F), (s32)&func_004B81D8, 1);
    pause_menu_add_item(player, func_0045E850(0x31D5), (s32)&func_004B8558, 1);
    pause_menu_add_item(player, func_0045E850(0x31D4), (s32)&func_004B84A8, 1);
    if ((D_00171BE6[0] != 0) || (D_0021F889 != 0)) {
        unlocked = 1;
    }
    pause_menu_add_item(player, func_0045E850(0x3264), (s32)&func_004B8500, unlocked);
    pause_menu_add_item(player, func_0045E850(0x31D3), (s32)&func_004B8448, unlocked);
    pause_menu_add_item(player, func_0045E850(0x362D), (s32)&func_004B7B48, 1);
    pause_menu_show_list(player, &func_004B7B48, func_0045E850(0x31CF));
}
