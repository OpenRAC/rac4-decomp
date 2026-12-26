#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

/* Updates the object interpolation parameters in the active transition states. */
extern f32 seconds_per_frame;
extern void moby_bob_position(void *, void *, void *, f32, f32, f32);
/* In state 0x7E (also reached through 0x99), calls `moby_bob_position` on the hero's moby with two
   hero values and a step scaled by frame time. */
void hero_update_moby_bob(char *hero)
{
    s32 state = *(s32 *)(hero + 0x25CC);
    if (state == 0x7E || (state == 0x99 && *(s32 *)(hero + 0x25D8) == 0x7E))
        moby_bob_position(*(void **)(hero + 0x2EF0), hero + 0x1C58, hero + 0x1C5C, 0.3f, seconds_per_frame * 6.981317043304443f * *(f32 *)(hero + 0x25C4), -1.0f);
}
