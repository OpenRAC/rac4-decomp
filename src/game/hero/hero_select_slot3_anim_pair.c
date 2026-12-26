#include "common.h"
#include "names/game.h"

/* Selects the animation pair for weapon slot 3. Always writes 1 to the first output and returns
   0, so no pair is ever selected. */
/* Interface reference: OpenRAC/rac1-decomp @ 1d8228cc0c81da7bc2bdc3e77479ee050e0ef434,
 * src/overlays/shared/hero_mapped_animations.c, select_hero_slot3_animation_pair.
 * Independently reconstructed and checked against RAC4 PAL retail. */
s32 hero_select_slot3_anim_pair(s32 hero, s32 anim_id, s32 *first_anim, s32 *second_anim)
{
    s32 list[20];
    *first_anim = 1;
    return 0;
}
