#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

extern void beam_emitter_init(void *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 cuboid_pair_get_endpoints_l05(u8 *moby, s32 index, vu0_q *start, vu0_q *end, f32 *scale);
extern void beam_damage_heroes_ahead_l05(u8 *, vu0_q, vu0_q, f32);
extern void func_L00_00680460(u8 *, vu0_q, vu0_q, f32);
extern void cuboid_beams_draw(void *);
extern void callback_list_append(void *, void (*)(void *), void *);
extern s32 draw_callbacks;

/* Initialise the object once, then process valid endpoint pairs and queue the draw callback. */
void beam_emitter_update_l05(u8 *moby)
{
    s32 state = moby[0x20];
    s32 i;
    vu0_q start;
    vu0_q end;
    f32 scale;

    switch (state) {
    case 0:
        beam_emitter_init(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            if (cuboid_pair_get_endpoints_l05(moby, i, &start, &end, &scale)) {
                beam_damage_heroes_ahead_l05(moby, start, end, scale);
                func_L00_00680460(moby, start, end, scale);
            }
        }
        callback_list_append(&draw_callbacks, cuboid_beams_draw, moby);
        break;
    case 2:
        break;
    }
}
