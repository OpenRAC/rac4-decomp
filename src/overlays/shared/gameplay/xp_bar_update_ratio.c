/* cflags: @divpad */
#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x14];
    f32 timer;
    u8 pad18[0x18];
    s32 start_time;
    u8 pad34[4];
    s32 duration;
} Type1;

extern void xp_bar_refresh();
extern Type1 player_progress_short[];

// Update the player's progress ratio from the shared timer and latch the flag once it completes.
void xp_bar_update_ratio(u8 *player) {
    Type1 *s = player_progress_short;
    f32 t;

    if (s->duration == 0) {
        xp_bar_refresh(player);
    }
    t = s->timer - (f32)s->start_time;
    *(f32 *)(player + 0x2FBC) = t / (f32)s->duration;
    if (player[0x2FB8] != 0) {
        *(f32 *)(player + 0x2FBC) = 1.0f;
    }
    if ((f32)s->duration <= t) {
        player[0x2FB8] = 1;
    }
}
