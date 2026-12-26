/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void callback_lists_clear(void);
extern void gfx_set_fill_color(s32, s32, s32);
extern void game_state_request(s32, s32, s32, s32, s32);

s32 D_0021FC94 = 0;
s32 game_state_seven_saved_arg = 0;
u8 *moby_array = 0;

extern u32 moby_list_end;

/* Requests game state 7 with the two given values kept in globals, clears the callback lists,
   blacks the screen and sets bit 0x80 of the +0x34 halfword of every moby. */
void game_state_7_enter(s32 first_value, s32 second_value) {
    u8 *moby;

    game_state_request(7, 1, 0, 0, 0);
    D_0021FC94 = second_value;
    game_state_seven_saved_arg = first_value;
    callback_lists_clear();
    gfx_set_fill_color(0, 0, 0);

    moby = moby_array;
    while ((u32)moby < moby_list_end) {
        *(u16 *)(moby + 0x34) |= 0x80;
        moby += 0x100;
    }
}
