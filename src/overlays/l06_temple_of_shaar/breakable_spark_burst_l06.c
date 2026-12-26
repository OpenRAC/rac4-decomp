#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_06.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x30];
    u8 f30;
    u8 pad31[1];
    s16 f32;
    u8 pad34[0x3C];
    f32 scale;
} Moby;

extern s32 zero_vector;
extern void moby_delete(Moby *);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void breakable_drop_bolts(Moby *);
extern vu0_q moby_local_to_world(Moby *, vu0_q, f32, f32, f32);
extern void moby_emit_spark_rings_l06(Moby *);

/* Blows the object up: sends its parts flying, throws sparks and removes it. place is read before it is set, as on the
 * disc: whatever is left in its slot goes to `moby_local_to_world`. */
void breakable_spark_burst_l06(Moby *moby) {
    vu0_q place[1];

    moby->f30 = 0x20;
    moby->f32 = 0x20;
    place[0] = moby_local_to_world(moby, place[0], moby->scale * 0.0f, moby->scale * 7.0f, moby->scale * 22.0f);
    moby_emit_spark_rings_l06(moby);
    moby_break_into_pieces(moby, 0xE, *(vu0_q *)&zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
    breakable_drop_bolts(moby);
    sound_play_moby(0, 0, moby);
    moby_delete(moby);
}
