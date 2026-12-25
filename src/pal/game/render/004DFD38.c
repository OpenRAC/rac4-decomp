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
extern s32 D_0021DE3C, game_frame_count, D_00221DFC;
extern void func_004DF7E0(s32, s32), func_004DFA40(void), func_004DFB00(s32, s32), sky_draw_shell(s32), func_004E03C8(void);
/* Draws the sky: updates the stars, rotates and draws each shell, and draws the stars with the
   chosen shell. */
void func_004DFD38(void)
{
    s32 active = 0, selected, amount, i;
    s32 flag = sprite_state->active;
    if (flag)
        active = sprite_state->players >= 2;
    if (active) {
        if (sprite_state->state == 0)
            func_004DF7E0(flag, 0);
        else
            func_004DFA40();
        selected = D_0021DE3C == 6;
    } else
        selected = 0;
    amount = (s32)((u32)game_frame_count - (u32)D_00221DFC);
    if (amount >= 3)
        amount = 2;
    for (i = 0; i < sprite_state->count; i++) {
        func_004DFB00(i, amount);
        sky_draw_shell(i);
        if (active && i == selected)
            func_004E03C8();
    }
    D_00221DFC = game_frame_count;
}
