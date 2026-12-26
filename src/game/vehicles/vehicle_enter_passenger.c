/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef int u128 __attribute__((mode(TI)));
typedef struct { u8 pad[0xBE]; u8 b0 : 3; u8 b3 : 1; u8 b4 : 1; u8 b5 : 3; } Type1;
extern void rumble_stop_hero(s32 arg0, void *arg1);
extern void func_0044E060(void *arg0, void *arg1, u128 arg2, s64 arg3);
extern void ui_overlays_request_forward(s32 index, u32 mask, s32 enable);
extern s32 is_online_game[];
extern s32 D_0021EDD8[];
extern u8 D_221280[];

/* Seats a hero in the vehicle's second seat: records both links, puts the hero in state 0x31 and
   updates the vehicle's camera target and flags. */
void vehicle_enter_passenger(u8 *vehicle, u8 *hero) {
    s32 player_index;

    if (*(u8 **)(vehicle + 0x32C) != hero) {
        func_0044E060(D_221280, hero, *(u128 *)(hero + 0xA0), 0);
    }
    if (hero[0x266D] != 0) {
        rumble_stop_hero(0, *(void **)(hero + 0x2F00));
        player_index = ((s32 (*)(u8 *))(*(void **)(*(u8 **)(hero + 0x14) + 0x4C)))(hero);
        ui_overlays_request_forward(player_index, 1, 0);
        if (is_online_game[0] == 0 && D_0021EDD8[0] == 1) {
            player_index = ((s32 (*)(u8 *))(*(void **)(*(u8 **)(hero + 0x14) + 0x4C)))(hero);
            ui_overlays_request_forward(player_index, 8, 0);
        }
    }
    *(u8 **)(vehicle + 0x2BC) = hero;
    *(s32 *)(vehicle + 0x32C) = 0;
    *(s32 *)(hero + 0x2F18) = 6;
    *(u8 **)(hero + 0x2EF4) = vehicle;
    *(s32 *)(hero + 0x2EF8) = 0;
    ((void (*)(u8 *, s32, s32, s32, s32))(*(void **)(*(u8 **)(hero + 0x14) + 0x3C)))(hero, 0x31, 1, 0, 1);
    vehicle[0x2FD] = 1;
    if (*(s32 *)(vehicle + 0x2B8) == 0) {
        *(u8 **)(*(u8 **)(vehicle + 0x2B0) + 0xB8) = *(u8 **)(hero + 0x2EF0);
    }
    *(s32 *)(vehicle + 0x2D8) &= 0xFFFFFBFF;
    if (*(s32 *)(hero + 0x2F14) == 0) {
        (*(Type1 **)(vehicle + 0x2B0))->b4 = 1;
        (*(Type1 **)(vehicle + 0x2B0))->b3 = 0;
    } else if (*(s32 *)(hero + 0x2F14) == 1) {
        (*(Type1 **)(vehicle + 0x2B0))->b3 = 1;
        (*(Type1 **)(vehicle + 0x2B0))->b4 = 0;
    }
    *(s32 *)(*(u8 **)(hero + 0x2EF0) + 0x98) = 0;
    if (hero[0x266D] == 0) {
        if (!(*(s32 *)(vehicle + 0x2D8) & 0x04000000)) {
            hero[0x2662] = 1;
        }
    } else {
        hero[0x2662] = 1;
    }
}
