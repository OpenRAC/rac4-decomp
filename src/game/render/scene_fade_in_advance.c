/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 prefix[0xC8];
    f32 fC8, fCC;
    s32 fD0;
    u8 tail[0x39C];
} State;

extern State camera_states[];
extern f32 D_002211D0[2];
extern s32 *hero_count_ptr;

/* Advance each active timer and report whether all have reached the limit. */
s32 scene_fade_in_advance(f32 step)
{
    s32 done = 1;
    s32 i;

    for (i = 0; i < *hero_count_ptr; i++) {
        camera_states[i].fC8 = 0.0f;
        D_002211D0[i] += step;
        if (D_002211D0[i] >= step + 1.0f) {
            D_002211D0[i] = step + 1.0f;
        } else {
            done = 0;
        }
    }
    return done;
}
