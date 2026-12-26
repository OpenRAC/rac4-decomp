#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct { s32 a; s32 b; u8 c; u8 pad[3]; } Entry;
extern Entry dpad_commands[];
extern s32 is_online_game;
extern s32 D_0021EDD8;
s32 D_0021F728[2] = { 13, 12 };
extern s32 ui_player_get_equipped_weapon(s32);
extern u32 ui_palette_get_color(s32, s32);
extern u32 ui_player_get_color(s32 a0, s32 a1);
extern s32 gui_context_current(void);

/* Returns the color of a d-pad entry: by its command type in single player, and in multiplayer a
   shared color whose alpha drops to 20 percent for the matching weapon. */
u32 dpad_hud_get_entry_color(s32 direction)
{
    s32 player = gui_context_current();
    u32 color;

    if (is_online_game == 0 && D_0021EDD8 == 1) {
        color = ui_palette_get_color(4, 3);
        if (ui_player_get_equipped_weapon(player == 0) == D_0021F728[direction])
            color = ((s32)((f32)(color >> 24) * 0.2f) << 24) | (color & 0xFFFFFF);
    } else {
        switch (dpad_commands[direction].a) {
        case 9:
            color = ui_palette_get_color(4, 3);
            break;
        case 12:
            color = ui_player_get_color(0, 2);
            break;
        default:
            color = 0x80D0D0D0;
            break;
        }
    }
    return color;
}
