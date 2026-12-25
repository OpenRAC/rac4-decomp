/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 gs_state_cache[];
extern s32 gs_state_cache_is_active(void *);
extern s32 func_0047BDC0(vu0_q, f32, f32 *);
extern s32 func_00453CB0(vu0_q *, f32);

/* Tests a sphere, with the given w in its place, against the world: the second way when the flag is set. */
s32 func_00452D98(s32 unused, vu0_q *center, f32 radius, f32 w) {
    vu0_q place = vu0_set_w(*center, vu0_w_float(w));

    if (gs_state_cache_is_active(gs_state_cache) != 0) {
        return func_00453CB0(&place, radius);
    }
    return func_0047BDC0(place, radius, NULL);
}
