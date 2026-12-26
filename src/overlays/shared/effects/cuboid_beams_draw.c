#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern s32 cuboid_pair_get_endpoints_l05(s32, s32, u128 *, u128 *, u128 *);
extern void beam_draw_crossed_quads(s32, u128, u128, f32);

/* For each of four slots, gets the beam's end points and width and draws the beam when the slot
   is in use. */
void cuboid_beams_draw(s32 moby) {
    u128 start;
    u128 end;
    f32 width;
    s32 i = 0;
    do {
        if (cuboid_pair_get_endpoints_l05(moby, i, &start, &end, (u128 *)&width))
            beam_draw_crossed_quads(moby, start, end, width);
        i++;
    } while (i < 4);
}
