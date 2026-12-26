/* cflags: -mno-split-addresses */
#include "common.h"
#include "pal/effect_0041B550.h"
#include "names/game.h"
#include "names/level_11.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern s32 explosion_spawn(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);

extern s32 game_frame_count;
extern PalEffectQuad zero_vector;

extern s32 sound_is_playing_on_moby(s32 arg0, s16 arg1);
extern s32 sound_play_moby(s32 arg0, s32 arg1, void *arg2);
extern void moby_delete(void *arg0);
extern f32 math_sin(f32);
extern s32 color_mix(s32, s32, f32);
extern void moby_restore_health(u8 *moby);
extern f32 moby_take_new_hit(u8 *moby);

// Runs `moby_restore_health` when state +0x20 is 0, refills the s16 at +0x6E from
// `sound_play_moby` when it is -1 or `sound_is_playing_on_moby` returns 0 for it, sets +0x60 from `color_mix`(0x40404040, -1, t) with t taken from
// `game_frame_count` % 55 through `math_sin`, and in state 1 subtracts `moby_take_new_hit`'s damage from
// vars+0x50, spawning the `explosion_spawn` effect and calling `moby_delete` when it drops to 0 or below.
void func_L11_00492500(u8 *moby) {
    u8 *vars;
    f32 damage;

    if (moby[0x20] == 0) {
        moby_restore_health(moby);
    }
    vars = *(u8 **)(moby + 0xAC);
    if (*(s16 *)(moby + 0x6E) != -1 && sound_is_playing_on_moby((s32)moby, *(s16 *)(moby + 0x6E)) == 0) {
        *(s16 *)(moby + 0x6E) = -1;
    }
    if (*(s16 *)(moby + 0x6E) == -1) {
        *(s16 *)(moby + 0x6E) = sound_play_moby(0, 4, moby);
    }
    *(s32 *)(moby + 0x60) = color_mix(
        0x40404040, -1,
        (math_sin((f32)(game_frame_count % 55) / 55.0f * 2.0f * 3.1415927f - 3.1415927f) + 1.0f) * 0.5f);
    if (moby[0x20] == 1) {
        damage = moby_take_new_hit(moby);
        if (damage > 0.0f) {
            *(f32 *)(vars + 0x50) -= damage;
            if (*(f32 *)(vars + 0x50) <= 0.0f) {
                explosion_spawn(*(PalEffectQuad *)(moby + 0x10), PAL_COLORED_EFFECT_ARGS(1.0f), zero_vector);
                moby_delete(moby);
            }
        }
    }
}
