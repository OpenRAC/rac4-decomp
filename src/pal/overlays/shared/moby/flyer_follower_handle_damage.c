/* cflags: -mno-split-addresses */
#include "common.h"
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern PalEffectQuad D_L05_00222A50;
extern s32 moby_handle_hit(void *);
extern s32 sound_play_moby(s32, s32, void *);
extern void moby_destroy_reward(u8 *);
extern void flyer_follower_deactivate(s32);
extern void hero_credit_kill(void *obj, s32 flag);

/* Once the vars float at +0x210 drops to zero, spawn the effect and finish the moby. */
s32 flyer_follower_handle_damage(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0xAC);

    moby_handle_hit(moby);
    if (*(f32 *)(vars + 0x210) <= 0.0f) {
        explosion_spawn(*(PalEffectQuad *)(moby + 0x10),
                      0, 10, 5, 10, 15, 0, 0, 0.4f, 0.0f, 0.0f, 2.0f,
                      0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                      0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                      D_L05_00222A50);
        sound_play_moby(0, 0, moby);
        moby_destroy_reward(moby);
        flyer_follower_deactivate((s32)moby);
        hero_credit_kill(moby, 0);
        return 0;
    }
    return 1;
}
