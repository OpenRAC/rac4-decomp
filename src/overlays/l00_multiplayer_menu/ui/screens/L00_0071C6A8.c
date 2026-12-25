#include "common.h"
#include "names/level_00.h"
#include "names/resident_data.h"

typedef struct { u8 pad[0x104]; u8 f104[10]; u8 f10E[10]; u8 pad2[0x0]; s32 f118; } Type2;
typedef struct { u8 pad[0x10]; s32 f10; u8 pad2[0x23D]; u8 f251; u8 pad3[0x8A]; s32 f2DC; } Type3;
extern s32 func_L00_0071B550(void *, s32);
extern void func_L00_0071BA48(void *, u32);
extern Type2 *match_setup;
extern Type2 *mp_menu_manager;
extern Type3 D_172160[];

/* Updates the six-button screen for a player in the 10-slot game list: requests page 0x2A (back)
   when the slot's state or the session flags call for it or on input 7, else refreshes the help
   text and handles the input. Returns 0 if the local player is not listed. */
s32 func_L00_0071C6A8(u8 *screen, s32 input) {
    Type2 *game;
    s32 i;
    s32 player_index;
    s32 selected;
    u8 *widget;

    player_index = -1;
    for (i = 0; i < 10; i++) {
        if (match_setup->f104[i] == D_172160[0].f10) {
            player_index = i;
            break;
        }
    }
    if (player_index < 0) {
        return 0;
    }
    game = match_setup;
    if ((game != 0 && game->f10E[player_index] == 5) || D_172160[0].f251 != 0 || D_172160[0].f2DC != 0
        || (game != 0 && game->f10E[0] >= 7) || input == 7) {
        mp_menu_manager->f118 = 0x2A;
        return 1;
    }
    selected = *(s32 *)(screen + 0x230);
    if (selected != -1) {
        widget = *(u8 **)(screen + (selected << 2) + 0xB0);
        func_L00_0071BA48(screen, (*(s32 (**)())(*(u8 **)(widget + 0x58) + 0x44))(widget));
    } else {
        func_L00_0071BA48(screen, 0xFFFFFFFF);
    }
    return func_L00_0071B550(screen, input) != 0;
}
