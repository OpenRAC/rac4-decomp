#include "pal/object_callback.h"
#include "pal/l01_callback_head.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

struct Obj;

extern void beam_emitter_init(void *);
extern void moby_set_state(struct Obj *, u8, s32);
extern s32 cuboid_pair_get_endpoints_l05(u8 *moby, s32 index, vu0_q *start, vu0_q *end, f32 *scale);
extern void beam_damage_heroes_ahead_l05(u8 *, vu0_q, vu0_q, f32);
/* L05 calls this empty hook with both endpoints and their scale. */
extern void func_L05_004D2CB0(u8 *, vu0_q, vu0_q, f32);
extern void cuboid_beams_draw(void *);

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
        moby_set_state((struct Obj *)moby, 1, -1);
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            if (cuboid_pair_get_endpoints_l05(moby, i, &start, &end, &scale)) {
                beam_damage_heroes_ahead_l05(moby, start, end, scale);
                func_L05_004D2CB0(moby, start, end, scale);
            }
        }
        callback_list_append(&draw_callbacks, cuboid_beams_draw, moby);
        break;
    case 2:
        break;
    }
}
