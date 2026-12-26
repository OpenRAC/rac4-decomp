#include "common.h"
#include "names/levels.h"
typedef unsigned int u128 __attribute__((mode(TI)));
void func_L00_005DE048(s32, s32, u128 *);
void muzzle_beam_draw(s32, u128);
void glow_three_sprites_draw(s32, u128);
/* Gets the moby's joint 1 position and draws the muzzle beam and glow there. */
void weapon_muzzle_effects_draw(s32 moby) {
    u128 joint;
    func_L00_005DE048(moby, 1, &joint);
    muzzle_beam_draw(moby, joint);
    glow_three_sprites_draw(moby, joint);
}
