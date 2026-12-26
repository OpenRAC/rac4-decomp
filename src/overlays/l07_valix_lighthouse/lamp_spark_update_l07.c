/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad00[0x70];
    f32 scale;
    u8 pad74[0x4C];
    vu0_q basis[3];
} Moby;

extern f32 D_0022248C;
extern s32 rand_below(s32);
extern vu0_q moby_local_to_world(Moby *, vu0_q, f32, f32, f32);
extern void lightning_bolt_random_draw(Moby *, vu0_q, vu0_q, f32, f32, f32, f32, f32, s32, s32, f32);

/* While the lights are low, throws a spark now and then from the top and the bottom of a lamp. The first call gets pos
 * before it is set, as on the disc (lq $a1, 0x0($sp)). */
void lamp_spark_update_l07(Moby *moby) {
    vu0_q pos[1];

    if (D_0022248C < 0.9f && rand_below(0xB) == 0) {
        u32 basis = (u32)moby->basis;

        pos[0] = moby_local_to_world(moby, pos[0], 0.0f, 0.0f, moby->scale * 6.5f);
        lightning_bolt_random_draw(moby, pos[0], *(vu0_q *)(basis + 0x20), moby->scale * 550.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0.2f);
        pos[0] = moby_local_to_world(moby, pos[0], 0.0f, 0.0f, moby->scale * 18.0f);
        lightning_bolt_random_draw(moby, pos[0], vu0_neg_xyz(*(vu0_q *)(basis + 0x20)), moby->scale * 550.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0.2f);
    }
}
