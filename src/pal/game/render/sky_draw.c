#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct Match {
    u8 pad[6];
    s16 count, state, active;
    s16 padC, players;
} Match;
extern Match *sprite_state;
extern s32 game_state, game_frame_count, sky_last_draw_frame;
extern void sky_generate_stars(s32, s32), sky_twinkle_stars(void), sky_rotate_shell(s32, s32), sky_draw_shell(s32), func_004E03C8(void);
/* Draws the sky: updates the stars, rotates and draws each shell, and draws the stars with the
   chosen shell. */
void sky_draw(void)
{
    s32 active = 0, selected, amount, i;
    s32 flag = sprite_state->active;
    if (flag)
        active = sprite_state->players >= 2;
    if (active) {
        if (sprite_state->state == 0)
            sky_generate_stars(flag, 0);
        else
            sky_twinkle_stars();
        selected = game_state == 6;
    } else
        selected = 0;
    amount = (s32)((u32)game_frame_count - (u32)sky_last_draw_frame);
    if (amount >= 3)
        amount = 2;
    for (i = 0; i < sprite_state->count; i++) {
        sky_rotate_shell(i, amount);
        sky_draw_shell(i);
        if (active && i == selected)
            func_004E03C8();
    }
    sky_last_draw_frame = game_frame_count;
}
